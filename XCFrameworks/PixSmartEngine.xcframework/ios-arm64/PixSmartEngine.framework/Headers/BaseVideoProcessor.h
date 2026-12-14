//
//  BaseVideoProcessor.h
//  PixSmartEngine
//
//  Created by PixSmart on 2026/5/28.
//

// BaseVideoProcessor.h
#import <Foundation/Foundation.h>
#import <AVFoundation/AVFoundation.h>
#import "VideoData.h"

NS_ASSUME_NONNULL_BEGIN

@class VideoData;
@protocol BaseVideoProcessorDelegate;

typedef NS_ENUM(NSInteger, ProcessorState) {
    ProcessorStateIdle,
    ProcessorStateInitializing,
    ProcessorStateProcessing,
    ProcessorStateStopped
};

@interface BaseVideoProcessor : NSObject

@property (nonatomic, strong) VideoData *videoData;
@property (nonatomic, weak) id<BaseVideoProcessorDelegate> delegate;
@property (nonatomic, assign) ProcessorState currentState;
@property (nonatomic, assign) NSInteger currentFrameIndex;
@property (nonatomic, assign) NSInteger totalFrames;
@property (nonatomic, assign) CMTime lastPresentationTime;

@property (nonatomic, strong, readonly) AVAssetTrack *videoTrack;
@property (nonatomic, strong, readonly) AVAssetTrack *audioTrack;

// 初始化方法

- (instancetype)initWithVideoData:(VideoData *)videoData delegate:(id<BaseVideoProcessorDelegate>)delegate;

// 公共处理流程
- (void)startProcessing;
- (void)stopProcessing;

// 子类可重写的方法
/// 门禁：联网鉴权、资源是否齐全等，在 prepareProcessing 之前调用；默认直接通过。
- (BOOL)ensurePrerequisitesWithError:(NSError * _Nullable * _Nullable)error;
/// 算法运行时初始化（依赖 prepare 得到的轨宽高等）。
- (BOOL)setupAlgorithmWithError:(NSError * _Nullable * _Nullable)error;
- (void)cleanupAlgorithm;
- (CMSampleBufferRef)processVideoFrame:(CMSampleBufferRef)frame error:(NSError * _Nullable * _Nullable)error;
- (void)processAudioFrame:(CMSampleBufferRef)frame; // 可选

// 配置
- (NSDictionary *)videoOutputSettings; // 解码输出设置
- (NSDictionary *)videoInputSettings;  // 编码输入设置
- (NSDictionary *)audioOutputSettings; // 音频解码设置
- (NSDictionary *)audioInputSettings;  // 音频编码设置

// 工具方法（子类可调用）
- (void)notifyFailure:(NSString *)errorMsg;
- (void)notifySuccess:(NSDictionary *)info;

@end

@protocol BaseVideoProcessorDelegate <NSObject>
- (void)onProcess:(NSInteger)current total:(NSInteger)total;
- (void)onProcessFinish:(NSDictionary *)info;
- (void)onProcessFailed:(NSDictionary *)errorInfo;
@end

NS_ASSUME_NONNULL_END
