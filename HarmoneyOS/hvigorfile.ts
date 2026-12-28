// 工程根目录 hvigorfile.ts
import { appTasks } from '@ohos/hvigor-ohos-plugin';
import fs from 'fs';

// 基础配置：保留 appTasks，不在这里直接写 signingConfig
const config: any = {
  system: appTasks,
  plugins: [],
};

// 如果本地签名配置文件存在，则动态加载并覆盖 signingConfig
const localSigningPath = './signing/signing-config.local.json';
if (fs.existsSync(localSigningPath)) {
  const signingMaterial = JSON.parse(fs.readFileSync(localSigningPath, 'utf-8'));
  config.config = {
    ohos: {
      overrides: {
        signingConfig: {
          type: 'HarmonyOS',
          material: signingMaterial, // 直接注入 material 对象
        },
      },
    },
  };
}

export default config;