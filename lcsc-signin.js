/**
 * 立创下单助手自动签到脚本
 * 
 * 使用方法:
 * 1. 设置 CONFIG 中的账号密码
 * 2. 通过浏览器 F12 观察登录和签到的实际接口
 * 3. 修改脚本中的 LOGIN_URL, SIGN_URL 和请求参数
 * 4. 运行: node lcsc-signin.js
 */

const axios = require('axios');
const crypto = require('crypto');

// ==================== 配置区域 ====================
const CONFIG = {
  username: '你的用户名/手机号/邮箱',
  password: '你的密码',
  
  // 登录接口 (需要通过 F12 观察实际地址)
  loginUrl: 'https://www.szlcsc.com/login/submit',
  
  // 签到接口 (需要通过 F12 观察实际地址)
  signUrl: 'https://www.szlcsc.com/user/sign/submit',
  
  // 登录后获取的 cookie 保存文件
  cookieFile: './lcsc_cookies.json',
};

// ==================== 辅助函数 ====================

/**
 * 简单的延迟函数
 */
function sleep(ms) {
  return new Promise(resolve => setTimeout(resolve, ms));
}

/**
 * 读取保存的 cookies
 */
function loadCookies() {
  try {
    const fs = require('fs');
    if (fs.existsSync(CONFIG.cookieFile)) {
      return JSON.parse(fs.readFileSync(CONFIG.cookieFile, 'utf8'));
    }
  } catch (e) {
    console.error('读取 cookies 失败:', e.message);
  }
  return null;
}

/**
 * 保存 cookies
 */
function saveCookies(cookies) {
  try {
    const fs = require('fs');
    fs.writeFileSync(CONFIG.cookieFile, JSON.stringify(cookies, null, 2));
    console.log('Cookies 已保存');
  } catch (e) {
    console.error('保存 cookies 失败:', e.message);
  }
}

// ==================== 核心功能 ====================

/**
 * 登录获取 cookie
 */
async function login() {
  console.log('开始登录...');
  console.log(`用户名: ${CONFIG.username}`);
  
  try {
    // ==========================================
    // TODO: 根据 F12 观察的实际登录接口修改以下内容
    // ==========================================
    
    // 密码可能需要 MD5 加密
    const passwordMd5 = crypto.createHash('md5').update(CONFIG.password).digest('hex');
    
    const response = await axios.post(CONFIG.loginUrl, {
      account: CONFIG.username,
      password: passwordMd5,  // 或原始密码，根据实际接口调整
      rememberMe: true,
    }, {
      headers: {
        'Content-Type': 'application/json',
        'User-Agent': 'Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/120.0.0.0 Safari/537.36',
        'Referer': 'https://www.szlcsc.com/',
      },
      // 是否需要保存并发送 cookie
      withCredentials: true,
    });
    
    console.log('登录响应:', response.status, response.data);
    
    // ==========================================
    // TODO: 根据实际响应提取 cookie/token
    // 返回格式可能是 { code, data: { token, ... } }
    // ==========================================
    
    // 示例: 假设 token 在 data.token 中
    const cookies = response.headers['set-cookie'] || [];
    const token = response.data?.data?.token;
    
    if (token || cookies.length > 0) {
      saveCookies({ token, cookies });
      console.log('登录成功!');
      return { token, cookies };
    }
    
    console.error('登录失败: 未获取到有效凭证');
    return null;
    
  } catch (error) {
    console.error('登录请求失败:', error.message);
    if (error.response) {
      console.error('响应状态:', error.response.status);
      console.error('响应数据:', error.response.data);
    }
    return null;
  }
}

/**
 * 执行签到
 */
async function signIn(auth) {
  console.log('开始签到...');
  
  try {
    // ==========================================
    // TODO: 根据 F12 观察的实际签到接口修改以下内容
    // ==========================================
    
    const response = await axios.post(CONFIG.signUrl, {
      // 签到参数，根据实际接口调整
      // 可能有: date, type, points 等字段
    }, {
      headers: {
        'Content-Type': 'application/json',
        'User-Agent': 'Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/120.0.0.0 Safari/537.36',
        'Referer': 'https://www.szlcsc.com/user/sign',
        // 如果需要登录 token
        'Authorization': auth.token ? `Bearer ${auth.token}` : undefined,
        // 如果需要 cookie
        'Cookie': auth.cookies?.map(c => c.split(';')[0]).join('; '),
      },
      withCredentials: true,
    });
    
    console.log('签到响应:', response.status, response.data);
    
    // ==========================================
    // TODO: 根据实际响应判断签到结果
    // ==========================================
    
    // 示例: 假设 code=200 表示成功
    if (response.data?.code === 200 || response.data?.success) {
      console.log('签到成功!');
    } else {
      console.log('签到结果:', response.data?.message || response.data);
    }
    
    return response.data;
    
  } catch (error) {
    console.error('签到请求失败:', error.message);
    if (error.response) {
      console.error('响应状态:', error.response.status);
      console.error('响应数据:', error.response.data);
    }
    return null;
  }
}

/**
 * 主流程
 */
async function main() {
  console.log('========== 立创下单助手自动签到 ==========\n');
  
  // 尝试加载已保存的登录凭证
  let auth = loadCookies();
  
  if (!auth) {
    // 需要重新登录
    auth = await login();
    if (!auth) {
      console.error('登录失败，程序退出');
      process.exit(1);
    }
    await sleep(1000);
  }
  
  // 执行签到
  await signIn(auth);
  
  console.log('\n========== 执行完成 ==========');
}

// 运行
main().catch(console.error);
