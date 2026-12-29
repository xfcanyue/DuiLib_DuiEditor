# DuiEditor

### 一. 开源说明


```
本项目是针对DuiLib开发的可视化界面设计工具，可实际工作中使用。
同时本项目维护了一个DuiLib库。
欢迎加入duilib设计器交流群：819272442，一起探讨和开发。
```

### 二.  项目帮助	

```
相关教程与说明：	
duilib设计器 DuiEditor简易教程 (DuiDesigner) （一）
https://blog.csdn.net/mmcanyu/article/details/106758857

duilib设计器 DuiEditor简易教程 (DuiDesigner) （二）
https://blog.csdn.net/mmcanyu/article/details/106799975

duilib设计器 DuiEditor简易教程 (DuiDesigner) （三）
https://blog.csdn.net/mmcanyu/article/details/106843748

DuiEditor高级教程
https://blog.csdn.net/mmcanyu/article/details/106976013

duilib仿百度网盘界面
https://blog.csdn.net/mmcanyu/article/details/108905986

DuiLib中图片属性的编辑
https://blog.csdn.net/mmcanyu/article/details/111148886

正式发布DuiLib脚本系统 结合angelscript 
https://blog.csdn.net/mmcanyu/article/details/112685524

DuiLib跨平台教程
https://blog.csdn.net/mmcanyu/article/details/162272826

```

### 三. 项目编译说明：

#### 用 xmake 构建 DuiLib 核心库

从仓库根目录运行。CI 使用 xmake 3.0.9 和 C++17；此入口不构建 MFC 编辑器、插件或 APK。

```powershell
xmake f -c -p windows -a x64 -m release -k static -y
xmake build DuiLib
xmake test
xmake install -o build/sdk
```

| 平台 | 后端 | CI 检查 |
| --- | --- | --- |
| Windows x64 | MSVC，Win32/GDI，Unicode | Debug、Release × 静态、DLL；HiDPI 示例链接、公共 API、独立 SDK 消费端 |
| Windows x86 | 同上，关闭两组 ATL 控件 | Release 静态与 DLL，同样验证安装包 |
| Linux / macOS | SDL3 + SDL3_ttf，UTF-8 | 构建依赖和静态库，链接桌面示例，以 dummy 视频驱动创建窗口、加载皮肤，运行 XML 测试 |
| Android arm64-v8a | NDK + SDL3 头文件 | 仅交叉编译并检查两份静态库，不代表 APK 链接或设备运行 |

* Windows 静态库另跑 `duilib_test`；动态库用 `-k shared`。没有 ATL 时同时加 `--no_imageboxex=y --no_activex=y`。
* [完整命令、SDK 与宿主接入](xmake说明.txt) · [CI](.github/workflows/build.yml)。

#### 原生工程与示例
```
DuiEditor2010.sln	VS2010解决方案  
DuiEditor2019.sln	VS2019解决方案  

编译选项说明：  
Debug				多字节 - 调试  
Release				多字节 - 发行  
UnicodeDebug		Unicode - 调试  
UnicodeRelease		Unicode - 发行  
xsDebug				静态库 - 多字节 - 调试  
xsRelease			静态库 - 多字节 - 发行  
xsUnicodeDebug		静态库 - Unicode - 调试  
xsUnicodeRelease	静态库 - Unicode - 发行  

除非为了兼容老项目，新项目优先使用Unicode版本。 

重要提醒：设计器非Unicode版本会出错！！！ Duilib库和相关插件无此限制。

```
### 四. 跨平台

Linux and macos
```
1, 编译安装SDL3
​cd 3rd
bash makeSDL.sh 或者 sh makeSDL.sh
SDL3会安装到 /usr/local/include 和 /usr/local/lib  

2，编译DuiLib
cd DuiLib

sh makeDuiLib.sh
sudo cmake --install build

或者使用 xmake：见本节开头，在仓库根目录构建。

MacOS可以使用xcode编译，项目路径：MacOS/DuiLib/DuiLib.xcodeproj

3，跨平台范例
Linux/gcc
MacOS/Test
MacOS/TestApp

4, 教程
https://blog.csdn.net/mmcanyu/article/details/162272826

```

Android
```
Windows平台交叉编译

1, 编译SDL3, SDL3_ttf
makeSDL_android.bat
makeSDL_ttf_android.bat

2, 编译DuiLib
makeDuiLib_android.bat

3, Android范例
Android\duidemo

4, 教程
https://blog.csdn.net/mmcanyu/article/details/162452831

```
### 五. 重要说明
```
设计器创建控件和修改属性依据`bin\DuiLib.xml`，理论上只要遵循这个约定的duilib版本都可以使用这款设计器。
```