// Web Serial API 和串口通信
let port = null;
let reader = null;
let writer = null;
let isConnected = false;

// 数据存储
let currentData = {
    mode: 'MANUAL',
    servoAngle: 90,
    servoTarget: 90,
    encoderValue: 0,
    encoderDelta: 0,
    ledState: false,
    scanDirection: 1,
    runTime: 0
};

// DOM 元素
const elements = {
    connectionStatus: document.getElementById('connectionStatus'),
    connectionText: document.getElementById('connectionText'),
    connectBtn: document.getElementById('connectBtn'),
    disconnectBtn: document.getElementById('disconnectBtn'),
    clearBtn: document.getElementById('clearBtn'),
    baudRate: document.getElementById('baudRate'),
    servoArm: document.getElementById('servoArm'),
    servoAngle: document.getElementById('servoAngle'),
    servoTarget: document.getElementById('servoTarget'),
    servoProgress: document.getElementById('servoProgress'),
    encoderKnob: document.getElementById('encoderKnob'),
    encoderValue: document.getElementById('encoderValue'),
    encoderDelta: document.getElementById('encoderDelta'),
    encoderButton: document.getElementById('encoderButton'),
    encoderButtonStatus: document.getElementById('encoderButtonStatus'),
    ledIndicator: document.getElementById('ledIndicator'),
    ledStatus: document.getElementById('ledStatus'),
    systemMode: document.getElementById('systemMode'),
    scanDirection: document.getElementById('scanDirection'),
    runTime: document.getElementById('runTime'),
    dataServoAngle: document.getElementById('dataServoAngle'),
    dataServoTarget: document.getElementById('dataServoTarget'),
    dataEncoder: document.getElementById('dataEncoder'),
    dataEncoderDelta: document.getElementById('dataEncoderDelta'),
    logContainer: document.getElementById('logContainer')
};

// 初始化事件监听
function initEventListeners() {
    elements.connectBtn.addEventListener('click', connectSerial);
    elements.disconnectBtn.addEventListener('click', disconnectSerial);
    elements.clearBtn.addEventListener('click', clearLogs);
}

// 连接串口
async function connectSerial() {
    try {
        if (!('serial' in navigator)) {
            alert('您的浏览器不支持 Web Serial API。请使用 Chrome、Edge 或其他支持 Web Serial API 的浏览器。');
            return;
        }

        port = await navigator.serial.requestPort();
        await port.open({
            baudRate: parseInt(elements.baudRate.value)
        });

        isConnected = true;
        updateConnectionStatus();
        addLog('串口已连接，波特率: ' + elements.baudRate.value);

        // 启动读取循环
        readLoop();

    } catch (error) {
        console.error('串口连接失败:', error);
        addLog('串口连接失败: ' + error.message);
        alert('串口连接失败: ' + error.message);
    }
}

// 断开串口连接
async function disconnectSerial() {
    try {
        if (reader) {
            await reader.cancel();
            reader = null;
        }

        if (writer) {
            await writer.close();
            writer = null;
        }

        if (port) {
            await port.close();
            port = null;
        }

        isConnected = false;
        updateConnectionStatus();
        addLog('串口已断开连接');

    } catch (error) {
        console.error('断开连接失败:', error);
        addLog('断开连接失败: ' + error.message);
    }
}

// 更新连接状态显示
function updateConnectionStatus() {
    if (isConnected) {
        elements.connectionStatus.classList.add('connected');
        elements.connectionText.textContent = '已连接';
        elements.connectBtn.disabled = true;
        elements.disconnectBtn.disabled = false;
        elements.baudRate.disabled = true;
    } else {
        elements.connectionStatus.classList.remove('connected');
        elements.connectionText.textContent = '未连接';
        elements.connectBtn.disabled = false;
        elements.disconnectBtn.disabled = true;
        elements.baudRate.disabled = false;
    }
}

// 读取串口数据循环
async function readLoop() {
    try {
        const textDecoder = new TextDecoder();
        let buffer = '';

        reader = port.readable.getReader();

        while (true) {
            const { value, done } = await reader.read();
            
            if (done) {
                break;
            }

            // 解码接收到的数据
            buffer += textDecoder.decode(value, { stream: true });

            // 按行处理数据
            const lines = buffer.split('\r\n');
            buffer = lines.pop(); // 保留不完整的行

            for (const line of lines) {
                if (line.trim()) {
                    processData(line);
                    addLog(line);
                }
            }
        }

    } catch (error) {
        if (error.name !== 'AbortError') {
            console.error('读取数据失败:', error);
            addLog('读取数据失败: ' + error.message);
        }
    }
}

// 处理接收到的数据
function processData(line) {
    // 解析模式
    if (line.includes('Mode:')) {
        const match = line.match(/Mode:\s*(\w+)/);
        if (match) {
            currentData.mode = match[1];
            elements.systemMode.textContent = match[1];
        }
    }

    // 解析舵机角度
    if (line.includes('Servo Angle:')) {
        const match = line.match(/Servo Angle:\s*(\d+)\s*degrees/);
        if (match) {
            currentData.servoAngle = parseInt(match[1]);
            updateServoDisplay();
        }
    }

    // 解析舵机目标角度
    if (line.includes('Servo Target:')) {
        const match = line.match(/Servo Target:\s*(\d+)\s*degrees/);
        if (match) {
            currentData.servoTarget = parseInt(match[1]);
            updateServoDisplay();
        }
    }

    // 解析编码器值
    if (line.includes('Encoder:')) {
        const match = line.match(/Encoder:\s*(-?\d+)/);
        if (match) {
            const newValue = parseInt(match[1]);
            currentData.encoderDelta = newValue - currentData.encoderValue;
            currentData.encoderValue = newValue;
            updateEncoderDisplay();
        }
    }

    // 解析运行时间
    if (line.includes('Time:')) {
        const match = line.match(/Time:\s*(\d+)\s*ms/);
        if (match) {
            currentData.runTime = parseInt(match[1]);
            elements.runTime.textContent = match[1] + ' ms';
        }
    }
}

// 更新舵机显示
function updateServoDisplay() {
    const angle = currentData.servoAngle;
    const target = currentData.servoTarget;

    // 更新角度数值
    elements.servoAngle.textContent = angle;
    elements.servoTarget.textContent = target;
    elements.dataServoAngle.textContent = angle + '°';
    elements.dataServoTarget.textContent = target + '°';

    // 更新舵机臂旋转角度 (-90° 到 +90° 对应 0° 到 180°)
    const rotation = angle - 90;
    elements.servoArm.setAttribute('transform', `rotate(${rotation}, 100, 100)`);

    // 更新进度条
    const progress = (angle / 180) * 100;
    elements.servoProgress.style.width = progress + '%';
}

// 更新编码器显示
function updateEncoderDisplay() {
    const value = currentData.encoderValue;
    const delta = currentData.encoderDelta;

    // 更新数值
    elements.encoderValue.textContent = value;
    elements.encoderDelta.textContent = delta > 0 ? '+' + delta : delta;
    elements.dataEncoder.textContent = value;
    elements.dataEncoderDelta.textContent = delta > 0 ? '+' + delta : delta;

    // 更新编码器旋转角度 (基于增量)
    // 每个单位增量对应一定角度
    const rotation = (value % 4) * 90; // 假设4个位置
    elements.encoderKnob.setAttribute('transform', `rotate(${rotation}, 100, 100)`);

    // 更新颜色
    elements.encoderDelta.style.color = delta > 0 ? '#2ecc71' : (delta < 0 ? '#e74c3c' : '#3498db');
}

// 模拟LED状态切换 (根据模式自动切换)
function updateLEDState() {
    // 在自动扫描模式下LED闪烁
    if (currentData.mode === 'AUTO_SCAN') {
        const isBlinking = Math.floor(currentData.runTime / 500) % 2 === 0;
        currentData.ledState = isBlinking;
    } else {
        // 手动模式下LED常亮
        currentData.ledState = true;
    }

    elements.ledIndicator.className = currentData.ledState ? 'led-inner on' : 'led-inner';
    elements.ledStatus.textContent = currentData.ledState ? '打开' : '关闭';
}

// 添加日志
function addLog(message) {
    const timestamp = new Date().toLocaleTimeString();
    const logEntry = document.createElement('div');
    logEntry.className = 'log-entry';
    logEntry.innerHTML = `<span class="timestamp">[${timestamp}]</span><span class="data">${escapeHtml(message)}</span>`;
    elements.logContainer.appendChild(logEntry);

    // 自动滚动到底部
    elements.logContainer.scrollTop = elements.logContainer.scrollHeight;

    // 限制日志条数
    const maxLogs = 100;
    while (elements.logContainer.children.length > maxLogs) {
        elements.logContainer.removeChild(elements.logContainer.firstChild);
    }
}

// 清空日志
function clearLogs() {
    elements.logContainer.innerHTML = '<div class="log-entry">日志已清空</div>';
}

// HTML 转义
function escapeHtml(text) {
    const div = document.createElement('div');
    div.textContent = text;
    return div.innerHTML;
}

// 更新LED显示（定时调用）
setInterval(updateLEDState, 100);

// 初始化
initEventListeners();

// 页面加载时的提示
window.addEventListener('load', () => {
    addLog('系统已启动，等待串口连接...');
});

// 页面关闭时的清理
window.addEventListener('beforeunload', async () => {
    if (isConnected) {
        await disconnectSerial();
    }
});

// 显示使用说明
function showInstructions() {
    const instructions = `
使用说明：

1. 确保您的STM32设备已通过USB连接到电脑
2. 点击"连接串口"按钮
3. 选择正确的串口设备
4. 设置波特率（默认115200）
5. 数据将自动显示在界面上

设备说明：
- 舵机：显示ES08A舵机的当前角度和目标角度
- 编码器：显示EC11旋转编码器的数值和增量
- LED：显示系统状态的LED指示灯

注意事项：
- 请确保您的浏览器支持Web Serial API
- 推荐使用Chrome、Edge等现代浏览器
- 串口断开后需要重新连接
`;

    alert(instructions);
}

// 在控制台输出调试信息
console.log('STM32 舵机控制系统监控面板已加载');
console.log('Web Serial API 支持:', 'serial' in navigator);

// 如果浏览器不支持Web Serial API，显示提示
if (!('serial' in navigator)) {
    setTimeout(() => {
        alert('您的浏览器不支持 Web Serial API。请使用 Chrome、Edge 或其他支持 Web Serial API 的浏览器。\n\n也可以考虑使用串口转TCP/IP的中间件，如 socat 或 pyserial。');
    }, 1000);
}
