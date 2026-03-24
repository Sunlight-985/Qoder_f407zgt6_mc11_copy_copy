# STM32F407ZGT6 舵机控制系统 - Web监控面板

这是一个用于监控STM32F407ZGT6舵机控制系统的Web监控面板，可以实时显示串口数据并以图形化方式展示设备状态。

## 功能特性

### 图形化设备显示
- **ES08A舵机**: 可视化显示舵机角度和旋转状态
- **EC11编码器**: 动态显示编码器旋转和数值变化
- **状态LED**: 显示系统工作状态

### 实时数据监控
- 系统模式（MANUAL / AUTO_SCAN）
- 舵机角度和目标角度
- 编码器数值和增量
- 系统运行时间
- 完整的数据日志

### 串口通信
- 支持Web Serial API（无需安装驱动）
- 可配置波特率（9600-115200）
- 自动解析和显示数据
- 实时日志记录

## 使用方法

### 1. 浏览器要求
- **推荐**: Google Chrome 89+
- **推荐**: Microsoft Edge 89+
- **其他**: 支持Web Serial API的现代浏览器

**注意**: Firefox和Safari目前不支持Web Serial API。

### 2. 系统要求
- STM32F407ZGT6开发板
- USB连接线
- Windows/macOS/Linux操作系统

### 3. 启动步骤

#### 方法1: 直接打开HTML文件
1. 将`web_dashboard`文件夹复制到任意位置
2. 使用Chrome或Edge浏览器打开`index.html`
3. 点击"连接串口"按钮
4. 选择您的STM32串口设备
5. 开始监控数据

#### 方法2: 使用本地HTTP服务器（推荐）
```bash
# 使用Python启动HTTP服务器
cd web_dashboard
python -m http.server 8000

# 使用Node.js启动HTTP服务器（需要先安装http-server）
npx http-server -p 8000

# 使用PHP内置服务器
php -S localhost:8000
```

然后在浏览器中访问: `http://localhost:8000`

### 4. 操作说明

#### 连接串口
1. 确保STM32设备已通过USB连接到电脑
2. 点击"连接串口"按钮
3. 在弹出的设备选择框中选择对应的串口
4. 设置波特率（默认115200，与STM32代码一致）
5. 等待连接成功

#### 查看数据
- 左侧面板显示设备的图形化状态
- 右侧面板显示详细的数值数据
- 底部显示完整的数据日志
- 所有数据实时更新

#### 断开连接
1. 点击"断开连接"按钮
2. 连接状态将更新为"未连接"
3. 可以重新连接或关闭浏览器

#### 清空日志
1. 点击"清空数据"按钮
2. 所有历史日志将被清除
3. 新数据会继续显示

## 数据格式说明

Web监控面板会自动解析以下格式的串口数据：

```
Mode: MANUAL
Servo Angle: 90 degrees
Servo Target: 90 degrees
Encoder: 0
Time: 1234 ms
----------------------------------------
```

### 数据字段说明
- `Mode`: 系统模式（MANUAL或AUTO_SCAN）
- `Servo Angle`: 舵机当前角度（0-180°）
- `Servo Target`: 舵机目标角度（0-180°）
- `Encoder`: 编码器当前值
- `Time`: 系统运行时间（毫秒）

## 设备显示说明

### ES08A舵机显示
- **蓝色图形**: 舵机外壳
- **红色指针**: 舵机臂，实时旋转
- **进度条**: 显示0-180°的角度范围
- **角度数值**: 显示当前角度和目标角度

### EC11编码器显示
- **深灰色圆盘**: 编码器外壳
- **银色旋钮**: 编码器旋钮，随数值变化旋转
- **数值显示**: 显示当前值和增量
- **按钮状态**: 显示按键按下/释放状态

### LED显示
- **红色**: LED关闭状态
- **绿色**: LED打开状态（带发光效果）
- **自动闪烁**: AUTO_SCAN模式下LED会闪烁

## 故障排除

### 无法连接串口
1. **检查浏览器**: 确保使用Chrome或Edge浏览器
2. **检查权限**: 首次连接需要授予浏览器串口访问权限
3. **检查波特率**: 确保波特率设置与STM32代码一致
4. **检查USB连接**: 确保USB线正常连接

### 数据不更新
1. **检查STM32输出**: 确认STM32正在通过UART3发送数据
2. **检查波特率**: 确保波特率设置正确
3. **刷新页面**: 尝试刷新浏览器页面
4. **重新连接**: 断开后重新连接串口

### 浏览器不支持Web Serial API
如果您的浏览器不支持Web Serial API，可以考虑以下替代方案：

#### 方案1: 使用串口转TCP/IP工具
```bash
# 使用socat将串口转为TCP/IP
socat -d -d pty,link=/tmp/ttyVS0,raw,echo=0 tcp-listen:8080,reuseaddr
```

#### 方案2: 使用WebSocket服务器
创建一个WebSocket服务器，读取串口数据并通过WebSocket发送到Web页面。

#### 方案3: 使用串口转蓝牙模块
使用蓝牙转串口模块，通过Web Bluetooth API进行通信。

## 自定义配置

### 修改波特率选项
编辑`index.html`文件，修改`baudRate`选择框的选项：
```html
<select id="baudRate">
    <option value="9600">9600</option>
    <option value="19200">19200</option>
    <!-- 添加其他波特率 -->
</select>
```

### 修改数据解析逻辑
编辑`script.js`文件中的`processData()`函数，添加新的数据解析规则。

### 修改界面样式
编辑`styles.css`文件，自定义颜色、字体、布局等。

## 技术说明

### Web Serial API
- 基于浏览器原生API，无需安装插件
- 支持现代浏览器的最新版本
- 提供安全的串口访问机制

### 数据流向
```
STM32 -> USB -> 串口 -> Web Serial API -> JavaScript -> DOM更新
```

### 实时更新机制
- 使用`requestAnimationFrame`或`setInterval`进行定时更新
- 数据解析使用正则表达式匹配
- 界面使用CSS transition实现平滑动画

## 系统要求

### 硬件
- STM32F407ZGT6开发板
- USB数据线
- 电脑（Windows/macOS/Linux）

### 软件
- Chrome 89+ 或 Edge 89+ 浏览器
- STM32固件（支持UART3串口输出）

## 注意事项

1. **浏览器安全**: Web Serial API只能在HTTPS或localhost环境下使用
2. **串口独占**: 同一时间只能有一个程序访问串口
3. **断开前清理**: 关闭页面前最好先断开串口连接
4. **数据格式**: 确保STM32输出的数据格式与面板解析逻辑一致

## 开发者信息

### 文件结构
```
web_dashboard/
├── index.html      # 主HTML文件
├── styles.css      # 样式表
├── script.js       # JavaScript逻辑
└── README.md       # 使用说明
```

### 主要API
- `navigator.serial.requestPort()`: 请求串口访问
- `port.open()`: 打开串口
- `port.readable.getReader()`: 创建数据读取器
- `port.writable.getWriter()`: 创建数据写入器（未实现）

## 许可证

本监控面板为开源项目，可自由使用和修改。

## 更新日志

### v1.0.0 (2026-03-24)
- 初始版本发布
- 支持基本的串口数据监控
- 图形化设备显示
- 实时数据更新

---

如有问题或建议，请联系开发者。
