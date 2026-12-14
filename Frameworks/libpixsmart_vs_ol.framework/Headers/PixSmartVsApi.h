/*******************************************************************************
Copyright(c) PixSmart, All right reserved.

This file is PixSmart's property. It contains PixSmart 's trade secret, proprietary
and confidential information.

The information and code contained in this file is only for authorized PixSmart
employees to design, create, modify, or review.

DO NOT DISTRIBUTE, DO NOT DUPLICATE OR TRANSMIT IN ANY FORM WITHOUT PROPER
AUTHORIZATION.

If you are not an intended recipient of this file, you must not copy,
distribute, modify, or take any action in reliance on it.

If you have received this file in error, please immediately notify PixSmart and
permanently delete the original and any copy of any file and any printout
thereof.
*******************************************************************************/

#ifndef PIXSMART_VS_API_H
#define PIXSMART_VS_API_H

#include "pixsmart_comdef.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef PIXSMART_VS_API
#define PIXSMART_VS_API __attribute__((visibility("default")))
#endif

#define PIXSMART_VS_VERSION_NAME "PIXSMART_VS_OL_3.0.2"

/* Error code */
#define PIXSMART_VS_SUCCESS 0
#define PIXSMART_VS_NOT_INIT -1
#define PIXSMART_VS_ERR -2

typedef void*                   PixSmartVsHandle;

// IMU Sensor types
typedef enum
{
    PIXSMART_VS_SENSORTYPE_ACCELEROMETER = 0x1,
    PIXSMART_VS_SENSORTYPE_GYROSCOPE = 0x2,
    PIXSMART_VS_SENSORTYPE_OIS = 0x3,
    PIXSMART_VS_SENSORTYPE_QUAT = 0x4,
} PIXSMART_VS_SENSORTYPE;

// Algo mode types
typedef enum
{
    PIXSMART_VS_MODE_EIS = 0,
    PIXSMART_VS_MODE_HORIZON = 1,
    PIXSMART_VS_MODE_EIS_AND_HORIZON = 2,
    PIXSMART_VS_MODE_LDC = 3,
    PIXSMART_VS_MODE_NONE = -1,
} PIXSMART_VS_MODE;

// Struct holding information of sensor data
typedef struct _tag_PIXSMART_VS_SENSORDATA
{
    PIXSMART_VS_SENSORTYPE  iSensorType;    // The type of sensor, PIXSMART_VS_SENSORTYPE_XXX
    MInt64                  llTimestamp;    // The timestamp of data in nano-seconds
    MFloat                  fData[4];       // The buffer holding sensor data
} PIXSMART_VS_SENSORDATA, *LPPIXSMART_VS_SENSORDATA;

typedef struct _tag_PIXSMART_VS_PARAM
{
    MPCChar licensePath;
    MPCChar binPath;
    MPCChar configFileName;
    MPCChar dumpPath;
    MUInt32 inWidth;
    MUInt32 inHeight;
    MUInt32 outWidth;
    MUInt32 outHeight;
    MInt32 isApp;
    PIXSMART_VS_MODE mode;
    MPCChar reserved1;
} PIXSMART_VS_PARAM, *LPPIXSMART_VS_PARAM;

typedef struct _tag_PIXSMART_VS_CROPREGION {
    MInt32 fullWidth;
    MInt32 fullHeight;
    MRECT cropRect;
} PIXSMART_VS_CROPREGION;

// Struct holding capture information of frame data
typedef struct _tag_PIXSMART_VS_FRAMEINFO
{
    MInt64              llTimestamp;            // The timestamp of frame data, in nano-seconds, 'android.sensor.exposureTime'
    MInt64              llExposureTime;         // The exposure time of the frame, in nano-seconds, 'android.sensor.timestamp'
    MFloat              fFocalLength;           // Current focal length, in unit of Millimeters
    MFloat              fZoomRatio;             // The zoom ratio of the frame
} PIXSMART_VS_FRAMEINFO, *LPPIXSMART_VS_FRAMEINFO;

typedef struct _tag_PIXSMART_VS_FRAME
{
    MInt32              i32Width;
    MInt32              i32Height;
    MInt32              pi32Pitch[4];
    PixSmartVsHandle    nativeBuffer;           // Native handle of graphic buffer
    MInt32              fd[4];                  // File descriptor of planes if the memory is from ION
} PIXSMART_VS_FRAME, *LPPIXSMART_VS_FRAME;

typedef struct _tag_PIXSMART_VS_FRAME_GL
{
    MInt32              i32Width;
    MInt32              i32Height;
    MInt32              texture;
    MInt32              frameBuffer;
    MInt32              isOes;
} PIXSMART_VS_FRAME_GL, *LPPIXSMART_VS_FRAME_GL;

typedef enum {
    FORMAT_I420 = 0,
    FORMAT_NV21 = 1,
    FORMAT_NV12 = 2,
} PIXSMART_VS_FRAME_YUV_FORMAT;

typedef struct {
    void * mDataY;
    void * mDataUv;
} PIXSMART_VS_FRAME_YUV_DATA;

typedef struct {
    int mY;
    int mUv;
} PIXSMART_VS_FRAME_YUV_DATA_STRIDE;

typedef struct _tag_PIXSMART_VS_FRAME_YUV
{
    MInt32                            i32Width;
    MInt32                            i32Height;
    PIXSMART_VS_FRAME_YUV_FORMAT      format;
    PIXSMART_VS_FRAME_YUV_DATA        data;
    PIXSMART_VS_FRAME_YUV_DATA_STRIDE stride;
} PIXSMART_VS_FRAME_YUV, *LPPIXSMART_VS_FRAME_YUV;

typedef struct _tag_PIXSMART_VS_WARPMAP {
    MInt32              i32Width;
    MInt32              i32Height;
    MInt32              pi32Pitch[2];
    MInt32*             gridX;
    MInt32*             gridY;
    MFloat              scaleX;
    MFloat              scaleY;
    MInt32              isSignedRange;
} PIXSMART_VS_WARPMAP, *LPPIXSMART_VS_WARPMAP;


typedef struct _tag_PIXSMART_VS_PV_TOKEN_RESULT{
    int result;
    char sn[100];
    char license_data[4096];
} PIXSMART_VS_TOKEN_RESULT, *LPPIXSMART_VS_TOKEN_RESULT;

#if defined(__ANDROID__)
#include <jni.h>

PIXSMART_VS_API void PixSmartVsCheckLicense(
        JNIEnv *env, jobject thiz,
        MPCChar licensePath,                                // [in] licensePath
        MPCChar serialNumber,                               // [in] serialNumber
        LPPIXSMART_VS_TOKEN_RESULT pTokenResultParam        // [out] Token result
);

PIXSMART_VS_API void PixSmartHorizonCheckLicense(
        JNIEnv *env, jobject thiz,
        MPCChar licensePath,                                // [in] licensePath
        MPCChar serialNumber,                               // [in] serialNumber
        LPPIXSMART_VS_TOKEN_RESULT pTokenResultParam        // [out] Token result
);
#endif

#if defined(__APPLE__)
PIXSMART_VS_API void PixSmartVsCheckLicense(
        MPCChar licensePath,
        MPCChar serialNumber,
        LPPIXSMART_VS_TOKEN_RESULT pTokenResultParam
);

PIXSMART_VS_API void PixSmartHorizonCheckLicense(
        MPCChar licensePath,
        MPCChar serialNumber,
        LPPIXSMART_VS_TOKEN_RESULT pTokenResultParam
);
#endif

// Initialize the algorithm engine
PIXSMART_VS_API int PixSmartVsInit(
        PixSmartVsHandle *pHandle,              // [in] Pointer to the handle of the algorithm engine
        LPPIXSMART_VS_PARAM pParam              // [in]  The parameters for algorithm engine
);

// Initialize the algorithm engine for a single instance
PIXSMART_VS_API int PixSmartVsInitSingleton(
        PixSmartVsHandle *pHandle,              // [in] Pointer to the handle of the algorithm engine
        LPPIXSMART_VS_PARAM pParam              // [in]  The parameters for algorithm engine
);

// Deinitialize the algorithm engine
PIXSMART_VS_API void PixSmartVsUninit(
        PixSmartVsHandle *pHandle               // [in] Pointer to the handle of the algorithm engine
);

// Set sensor data. Data of the same type must be sent in ascending order of timestamp
PIXSMART_VS_API void PixSmartVsSetSensorData(
        PixSmartVsHandle *pHandle,              // [out] Pointer to the handle of the algorithm engine
        LPPIXSMART_VS_SENSORDATA pSensorData,   // [in] The data of sensor
        MInt32 nCount                           // [in] The number of datas
);

// Set crop info
PIXSMART_VS_API void PixSmartVsSetCropInfo(
        PixSmartVsHandle *pHandle,              // [in] Pointer to the handle of the algorithm engine
        PIXSMART_VS_CROPREGION sensorCropRegion,// [in] Sensor crop ROI [specified in active array domain]
        PIXSMART_VS_CROPREGION preCropRegion,   // [in] Previous applied crop on input frame [specified in active array domain]
        PIXSMART_VS_CROPREGION postCropRegion   // [in] Applied crop after process [specified in input domain]
);

// Set pose crop
PIXSMART_VS_API void PixSmartVsSetExtraCrop(
        PixSmartVsHandle *pHandle,              // [in] Pointer to the handle of the algorithm engine
        PIXSMART_VS_CROPREGION extraCropRegion  // [in] Applied crop after stabilize process
);

// PreProcess
PIXSMART_VS_API long PixSmartVsPreProcess(
        PixSmartVsHandle *pHandle,              // [in] Pointer to the handle of the algorithm engine
        LPPIXSMART_VS_FRAMEINFO pFrameInfo      // [in] The capture information of source image
);

// Stabilize image
PIXSMART_VS_API int PixSmartVsProcess(
        PixSmartVsHandle *pHandle,              // [in] Pointer to the handle of the algorithm engine
        LPPIXSMART_VS_FRAMEINFO pFrameInfo,     // [in] The capture information of source image
        LPPIXSMART_VS_FRAME pSrcFrame,          // [in] The source frame
        LPPIXSMART_VS_FRAME pDstFrame           // [in/out] The result frame
);

// Stabilize image
PIXSMART_VS_API int PixSmartVsProcess2(
        PixSmartVsHandle *pHandle,              // [in] Pointer to the handle of the algorithm engine
        LPPIXSMART_VS_FRAMEINFO pFrameInfo,     // [in] The capture information of source image
        LPPIXSMART_VS_FRAME pSrcFrame,          // [in] The source frame
        LPPIXSMART_VS_FRAME pPreviewFrame,      // [in/out] The result frame
        LPPIXSMART_VS_FRAME pRecordFrame        // [in/out] The result frame
);

// Stabilize image
PIXSMART_VS_API long PixSmartVsProcess3(
        PixSmartVsHandle *pHandle,              // [in] Pointer to the handle of the algorithm engine
        LPPIXSMART_VS_FRAMEINFO pFrameInfo,     // [in] The capture information of source image
        LPPIXSMART_VS_FRAME_YUV pSrcFrame,      // [in] The source frame
        LPPIXSMART_VS_FRAME_YUV pDstFrame       // [in/out] The result frame
);

// Stabilize image
PIXSMART_VS_API long PixSmartVsProcessGL(
        PixSmartVsHandle *pHandle,              // [in] Pointer to the handle of the algorithm engine
        LPPIXSMART_VS_FRAMEINFO pFrameInfo,     // [in] The capture information of source image
        LPPIXSMART_VS_FRAME_GL pSrcFrame,       // [in] The source frame
        LPPIXSMART_VS_FRAME_GL pDstFrame        // [in/out] The result frame
);

// Stabilize image
PIXSMART_VS_API int PixSmartVsProcessImage(
        PixSmartVsHandle *pHandle,              // [in] Pointer to the handle of the algorithm engine
        LPPIXSMART_VS_FRAMEINFO pFrameInfo,     // [in] The capture information of source image
        LPPIXSMART_VS_FRAME_YUV pSrcFrame,      // [in] The source frame
        LPPIXSMART_VS_FRAME_YUV pDstFrame       // [in/out] The result frame
);

// Stabilize image
PIXSMART_VS_API long PixSmartVsProcessWarpMap(
        PixSmartVsHandle *pHandle,              // [in] Pointer to the handle of the algorithm engine
        LPPIXSMART_VS_FRAMEINFO pFrameInfo,     // [in] The capture information of source image
        LPPIXSMART_VS_FRAME pSrcFrame,          // [in] The source frame
        LPPIXSMART_VS_FRAME pDstFrame,          // [in] The result frame
        LPPIXSMART_VS_WARPMAP pWarpMap          // [in/out] The warp map
);

PIXSMART_VS_API double PixSmartVsGetScale(
        PixSmartVsHandle *pHandle               // [in] Pointer to the handle of the algorithm engine
);

// Get image crop
PIXSMART_VS_API int PixSmartVsGetCrop(
        PixSmartVsHandle *pHandle,              // [in] Pointer to the handle of the algorithm engine
        MInt32           imgWidth,              // [in] Image width without a stride
        MInt32           imgHeight,             // [in] Image height without a stride
        MInt32           *leftTopOffsetX,       // [out] left top offset x in image width
        MInt32           *leftTopOffsetY,       // [out] left top offset y in image height
        MInt32           *rightDownOffsetX,     // [out] right down offset x in image width
        MInt32           *rightDownOffsetY      // [out] right down offset y in image height
);

PIXSMART_VS_API int PixSmartVsGetTranspose(
        PixSmartVsHandle *pHandle,              // [in] Pointer to the handle of the algorithm engine
        MRECT activeRect,                       // [in] Active area
        MRECT srcRect,                          // [in] The source rect relative to the active area
        PMRECT dstRect                          // [out] The result rect relative to the active area
);

PIXSMART_VS_API int PixSmartVsDrawYuv(
        PixSmartVsHandle *pHandle,              // [in] Pointer to the handle of the algorithm engine
        LPPIXSMART_VS_FRAME_GL pSrcFrame,       // [in]  The source frame
        LPPIXSMART_VS_FRAME_GL pDstFrame        // [in/out] The result frame
);

PIXSMART_VS_API int PixSmartVsGetCacheFrameNum(
        PixSmartVsHandle *pHandle               // [in] Pointer to the handle of the algorithm engine
);

PIXSMART_VS_API int PixSmartVsGetImuDelayMs(
        PixSmartVsHandle *pHandle               // [in] Pointer to the handle of the algorithm engine
);

PIXSMART_VS_API void PixSmartVsSetTargetZoomRatio(
        PixSmartVsHandle *pHandle,              // [in] Pointer to the handle of the algorithm engine
        MFloat zoomRatio                        // [in] Zoom ratio for output frame
);

PIXSMART_VS_API void PixSmartVsSetEnable(
        PixSmartVsHandle *pHandle,              // [in] Pointer to the handle of the algorithm engine
        MInt32 enable                           // [in] Enable for algorithm
);

PIXSMART_VS_API void PixSmartVsSetPoseEnable(
        PixSmartVsHandle *pHandle,              // [in] Pointer to the handle of the algorithm engine
        MInt32 enable                           // [in] Enable for pose algorithm
);

PIXSMART_VS_API void PixSmartVsSetGlDebug(
        PixSmartVsHandle *pHandle,              // [in] Pointer to the handle of the algorithm engine
        MInt32 glDebug                          // [in] GLDebug for algorithm
);

PIXSMART_VS_API void PixSmartVsSetHorizonAngle(
        PixSmartVsHandle *pHandle,              // [in] Pointer to the handle of the algorithm engine
        MFloat angle                            // [in] Angle for horizon, Range in (0, 180]
);

PIXSMART_VS_API void PixSmartVsSetScale(
        PixSmartVsHandle *pHandle,              // [in] Pointer to the handle of the algorithm engine
        MFloat scale                            // [in] Scale for image frame, Range in (0, 1]
);

PIXSMART_VS_API void PixSmartVsSetLogEnable(
        PixSmartVsHandle *pHandle,              // [in] Pointer to the handle of the algorithm engine
        MInt32 enable                           // [in] Enable for log
);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif //PIXSMART_VS_API_H
