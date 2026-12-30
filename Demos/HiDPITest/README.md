# HiDPITest — DPI 验证窗

运行时切换 96/120/144/168/192 DPI，验证字体、固定尺寸控件、边框
和文本内边距缩放一致；跨显示器拖动可验证 `WM_DPICHANGED` 路径。

```powershell
xmake build duilib_hidpi
xmake run duilib_hidpi
```

- 界面由 `HiDPI.xml` 描述，复制到输出目录；移动示例时需保留该文件。
- 启动时调用 `CDpiWin32::SetPerMonitorV2Awareness()` 开启进程级
  Per-Monitor DPI 感知（需在创建首个窗口前调用）。
- 窗口通过 `CUIFrameWndWin32` 创建，并按主显示器 DPI 初始化；跨屏
  `WM_DPICHANGED` 由 `CPaintManagerUI::MessageHandler()` 统一处理。
- 窗口内按钮用于验证运行时 `SetAllDPI` 切换后的字体、尺寸、边框与
  内边距缩放。
- 该演示仅支持 Win32，目标默认关闭（`set_default(false)`），需要显式
  构建或 `xmake run duilib_hidpi`。