#import "PixSmartLicenseAuth.h"

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSUInteger, PSAuthType) {
    PSAuthTypeVideoStabilization = 1, // EIS（电子防抖）
    PSAuthTypeImageHorizon = 2, // 图片地平线矫正
    PSAuthTypeSuperNight = 3, // 超级夜景（HDR 多帧）
};

@interface PixSmartLicenseAuth (Private)

/// Processor 内部鉴权；同 SN 已 prepare 成功则只回填 licensePath，不再联网。
+ (BOOL)authForType:(PSAuthType)type
                 sn:(nullable NSString *)sn
        licensePath:(NSString * _Nullable * _Nullable)path
              error:(NSError * _Nullable * _Nullable)error;

@end

NS_ASSUME_NONNULL_END
