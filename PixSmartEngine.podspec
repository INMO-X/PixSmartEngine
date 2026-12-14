#
# Binary pod. Copied to the public repo as PixSmartEngine.podspec.
# Vendor dylibs are device-only and are not merged into the static archive.
#
Pod::Spec.new do |s|
  s.name             = 'PixSmartEngine'
  s.version          = '0.1.2'
  s.summary          = 'PixSmart stabilization, horizon and night wrapper (static XCFramework)'
  s.description      = <<-DESC
  PixSmart 视频防抖、图片地平线与超级夜景的静态包装。厂商动态库单独随包分发，
  不合并进本静态库。授权与模型在 PixSmartEngine.bundle，bundle 名不能改。
                       DESC

  s.license          = { :type => 'MIT', :file => 'LICENSE' }
  s.author           = { 'jiangqi' => 'jiangqi@inmo.com' }
  s.homepage         = 'https://github.com/INMO-X/PixSmartEngine'
  s.source           = { :git => 'https://github.com/INMO-X/PixSmartEngine.git', :tag => s.version.to_s }

  s.ios.deployment_target = '15.0'
  s.swift_version    = '5.0'
  s.static_framework = true

  s.vendored_frameworks = [
    'XCFrameworks/PixSmartEngine.xcframework',
    'Frameworks/libpixsmart_vs_ol.framework',
    'Frameworks/libpixsmart_vs_pose.framework',
    'Frameworks/SxsHdrIotFramework.framework',
    'Frameworks/SxsHdrIotCode.framework'
  ]

  s.frameworks = %w[OpenGLES AVFoundation CoreMedia CoreVideo UIKit ImageIO]
  s.libraries = %w[c++]
  s.resource_bundles = {
    'PixSmartEngine' => [
      'PixSmartEngine/Resources/PixSmartLicenses/*',
      'PixSmartEngine/Resources/PixSmartModels/*',
      'PixSmartEngine/Resources/PrivacyInfo.xcprivacy'
    ]
  }
  s.pod_target_xcconfig = {
    'CLANG_ALLOW_NON_MODULAR_INCLUDES_IN_FRAMEWORK_MODULES' => 'YES'
  }
end
