# PixSmartEngine

视频防抖、图片地平线与超级夜景的 **静态 XCFramework**。包装层是静态库。四个厂商动态库只有真机 arm64，单独随包分发，不合并进静态归档。

## 环境

- iOS 15.0+
- Xcode 15+
- CocoaPods，`use_frameworks!` 静态或动态均可

## 安装

```ruby
platform :ios, '15.0'
use_frameworks! :linkage => :static

target 'YourApp' do
  pod 'PixSmartEngine', :git => 'https://github.com/INMO-X/PixSmartEngine.git', :tag => '0.1.5'
end
```

资源 bundle 名固定为 **`PixSmartEngine`**（授权、模型、隐私清单）。不能改名。

## 用法

```objc
#import <PixSmartEngine/PixSmartLicenseAuth.h>

NSArray *missing = [PixSmartLicenseAuth missingResourceFileNames];
[PixSmartLicenseAuth prepareWithSerialNumber:serialNumber];
```

在手机还能上网时做预鉴权，成功后同一序列号可以离线。时机见 [docs/AUTH.md](docs/AUTH.md)。接入见 [docs/USAGE.md](docs/USAGE.md)，隐私见 [docs/PRIVACY.md](docs/PRIVACY.md)。

厂商库没有模拟器切片，防抖、地平线和夜景需要真机。[Example/](Example/) 用 tag `0.1.5`。
