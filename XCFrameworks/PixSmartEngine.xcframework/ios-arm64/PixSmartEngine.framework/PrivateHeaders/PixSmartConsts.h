//
//  PixSmartConsts.h
//  PixSmartEngine
//
//  Created by Jefferson on 2026/10/10.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

#if DEBUG
static BOOL isLogEnable = YES;
#else
static BOOL isLogEnable = NO;
#endif

typedef NS_ENUM(NSInteger, PixSmartErrorCode) {
    /// 缺失鉴权文件
    PixSmartErrorCodeMissLicense = -1,
    /// 联网鉴权失败
    PixSmartErrorCodeAuthFailed = -2,
    /// SDK 初始化失败
    PixSmartErrorCodeSDKInitFailed = -3,
    /// 地平线图片转码失败
    PixSmartErrorCodeImageConvertFailed = -4,
};

NS_ASSUME_NONNULL_END
