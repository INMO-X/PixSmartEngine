# PixSmartEngine 接入

iOS 15+。厂商库只有真机 arm64，防抖、地平线和超级夜景需要真机。

```ruby
platform :ios, '15.0'
use_frameworks! :linkage => :static

target 'YourApp' do
  pod 'PixSmartEngine', :git => 'https://github.com/INMO-X/PixSmartEngine.git', :tag => '0.1.2'
end
```

资源 bundle 名固定为 `PixSmartEngine`。

```objc
#import <PixSmartEngine/PixSmartLicenseAuth.h>

NSArray<NSString *> *missing = [PixSmartLicenseAuth missingResourceFileNames];
// 空数组表示授权 data 与模型 bin 都在 PixSmartEngine.bundle 里

[PixSmartLicenseAuth prepareWithSerialNumber:serialNumber];
```

在手机还能上网时调用 `prepareWithSerialNumber:`（拿到眼镜 SN 之后、连眼镜 Wi-Fi 之前）。同一 SN 成功后可以离线。鉴权文件和模型路径不要自己拼，见 `docs/AUTH.md`。
