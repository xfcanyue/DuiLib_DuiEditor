import { window } from '@kit.ArkUI';
import { BusinessError } from '@kit.BasicServicesKit';
import { hilog } from '@kit.PerformanceAnalysisKit';

const DOMAIN = 0x0000;

@Entry
@Component
struct Index {
  aboutToAppear(): void {
    window.getLastWindow(getContext(this)).then((win: window.Window) => {
      try {
        win.setWindowDecorVisible(false);
        hilog.info(DOMAIN, 'SDL/WIN', 'window decor hidden');
      } catch (error) {
        const err = error as BusinessError;
        hilog.error(DOMAIN, 'SDL/WIN', 'setWindowDecorVisible failed: %{public}d %{public}s', err.code, err.message);
      }
    }).catch((err: BusinessError) => {
      hilog.error(DOMAIN, 'SDL/WIN', 'getLastWindow failed: %{public}d %{public}s', err.code, err.message);
    });
  }

  build() {
    Row() {
      Column() {
        XComponent({ id: 'SDL_XComponent', type: XComponentType.SURFACE, libraryname: 'SDL3' }).id('SDL_XComponent')
      }
      .width('100%')
    }
    .height('100%')
  }
}