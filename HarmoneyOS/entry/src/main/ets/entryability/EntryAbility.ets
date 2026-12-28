import { abilityAccessCtrl, AbilityConstant, UIAbility, Want } from '@kit.AbilityKit';
import { hilog } from '@kit.PerformanceAnalysisKit';
import { window } from '@kit.ArkUI';
import { BusinessError } from '@kit.BasicServicesKit';
import { i18n } from '@kit.LocalizationKit';
import { inputMethod } from '@kit.IMEKit';
import { fileIo as fs } from '@kit.CoreFileKit';
import { resourceManager } from '@kit.LocalizationKit';
import pointer from "@ohos.multimodalInput.pointer";
import sdl from 'libSDL3.so';

const DOMAIN = 0x0000;

export default class EntryAbility extends UIAbility {
  onCreate(want: Want, launchParam: AbilityConstant.LaunchParam): void {
    hilog.info(DOMAIN, 'SDL/STARTUP', '%{public}s', 'Handing control from ArkTS to native SDL.');
    hilog.info(DOMAIN, 'SDL/RES', 'filesDir = %{public}s', this.context.filesDir);

    try {
      this.copyRawfileToSandbox('skin');
      this.copyRawfileToSandbox('fonts');
      hilog.info(DOMAIN, 'SDL/RES', 'rawfile copy done');
    } catch (e) {
      hilog.error(DOMAIN, 'SDL/RES', 'rawfile copy failed: %{public}s', JSON.stringify(e));
    }

    try {
      sdl.provideArkTSObjects(
        this,
        abilityAccessCtrl.createAtManager(),
        i18n.System,
        pointer.setPointerVisibleSync,
        inputMethod.getController()
      );
    } catch (e) {
      hilog.info(DOMAIN, 'SDL/STARTUP', '%{public}s', 'Exception thrown! App will not start.');
    }

    // ─────────────────────────────────────────────────────────────
    // 延迟到 SDL 的 onWindowStageCreate 执行完后，再设置无边框全屏
    // ─────────────────────────────────────────────────────────────
    setTimeout(() => {
      this.applyBorderlessWindow();
    }, 300);
  }

  private applyBorderlessWindow(): void {
    window.getLastWindow(this.context).then((mainWindow: window.Window) => {
      try {
        // 1. 隐藏标题栏的图标、名称、背景
        mainWindow.setWindowDecorVisible(false);

        // 2. 隐藏右上角三键（最小化/最大化/关闭）
        mainWindow.setWindowTitleButtonVisible(false, false, false);

        // 3. 内容延伸到状态栏/导航栏区域
        mainWindow.setWindowLayoutFullScreen(true);

        // 4. 隐藏状态栏和导航栏（手机/平板）
        const names: Array<'status' | 'navigation'> = [];
        mainWindow.setWindowSystemBarEnable(names);

        hilog.info(DOMAIN, 'SDL/WIN', 'window decor + buttons hidden, fullscreen layout enabled');
      } catch (err) {
        const e = err as BusinessError;
        hilog.error(DOMAIN, 'SDL/WIN', 'set decor failed: code=%{public}d, msg=%{public}s', e.code, e.message);
      }
    }).catch((err: BusinessError) => {
      hilog.error(DOMAIN, 'SDL/WIN', 'getLastWindow failed: code=%{public}d, msg=%{public}s', err.code, err.message);
    });
  }

  private copyRawfileToSandbox(rawDir: string): void {
    const filesDir = this.context.filesDir;
    this.copyDirRecursive(this.context.resourceManager, rawDir, `${filesDir}/${rawDir}`);
  }

  private copyDirRecursive(
    resMgr: resourceManager.ResourceManager,
    rawDir: string,
    dstDir: string
  ): void {
    if (!fs.accessSync(dstDir)) {
      fs.mkdirSync(dstDir, true);
    }

    let entries: string[] = [];
    try {
      entries = resMgr.getRawFileListSync(rawDir);
    } catch (e) {
      return;
    }

    for (const name of entries) {
      const rawPath = `${rawDir}/${name}`;
      const dstPath = `${dstDir}/${name}`;

      try {
        const content: Uint8Array = resMgr.getRawFileContentSync(rawPath);
        const file = fs.openSync(
          dstPath,
          fs.OpenMode.CREATE | fs.OpenMode.WRITE_ONLY | fs.OpenMode.TRUNC
        );
        fs.writeSync(file.fd, content.buffer);
        fs.closeSync(file);
        hilog.info(DOMAIN, 'SDL/RES', 'copied: %{public}s (%{public}d bytes)', rawPath, content.length);
      } catch (e) {
        this.copyDirRecursive(resMgr, rawPath, dstPath);
      }
    }
  }
}