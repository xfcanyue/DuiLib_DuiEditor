# HiDPITest —— DPI 验证窗

运行时切换 96/120/144/168/192 DPI，肉眼验证字体、固定尺寸控件、边框、
文本内边距的整体缩放一致性；跨显示器拖动验证 `WM_DPICHANGED` 链路。

```powershell
xmake build duilib_hidpi
xmake run duilib_hidpi
```

- 构建后会把 `HiDPI.xml` 复制到程序目录，移动示例时请保留该文件。
- `Window` 节点用于设置窗口属性，`Font` 等配置节点与根控件并列。
  将所有可见控件放在同一个根 `VerticalLayout` 中。
- `/nodpi` 诊断开关：`duilib_hidpi.exe /nodpi` 关闭 opt-in（库内
  创建期一切 DPI 干预跳过、基类主屏兜底也不做），用于区分"DPI 初始化
  问题"与"绘制链路问题"。
- 宿主接入示例：首个窗口前
  `CPaintManagerUI::EnablePerMonitorDPIAwareness()`（进程级 Per-Monitor
  感知）+ `CPaintManagerUI::SetInitDPIFromMonitor(true)`（窗口初建即按
  所在显示器取 DPI 并同步放大窗口物理尺寸，先于皮肤解析/首次布局）。
  `WM_DPICHANGED` 跨屏变化由 Win32 窗口管理器统一处理
  （采用系统建议矩形），宿主不应提前拦截该消息；运行时
  切换仍可用窗口上的 DPI 按钮组。
- 窗口上的按钮仅验证库内 DPI 切换；系统消息链需在实际跨屏时另行验证。
- 此示例仅适用于 Win32，不进默认构建（`set_default(false)`）。
