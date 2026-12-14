/*----------------------------------------------------------------------------------------------
*
* This file is PixSmart's property. It contains PixSmart's trade secret, proprietary and
* confidential information.
*
* The information and code contained in this file is only for authorized PixSmart employees
* to design, create, modify, or review.
*
* DO NOT DISTRIBUTE, DO NOT DUPLICATE OR TRANSMIT IN ANY FORM WITHOUT PROPER AUTHORIZATION.
*
* If you are not an intended recipient of this file, you must not copy, distribute, modify,
* or take any action in reliance on it.
*
* If you have received this file in error, please immediately notify PixSmart and
* permanently delete the original and any copy of any file and any printout thereof.
*
*-------------------------------------------------------------------------------------------------*/

#ifndef PIXSMART_HDR_TYPE_DEF_H
#define PIXSMART_HDR_TYPE_DEF_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* PixSmartHdrStatus: Error code */
#define PIXSMART_HDR_SUCCESS 0            /* success */
#define PIXSMART_HDR_ERR_NOT_INIT -1      /* not init or init failure */
#define PIXSMART_HDR_ERR_WRONG_PARAM -2   /* wrong parameter */
#define PIXSMART_HDR_ERR_OOM -3           /* out of memory */
#define PIXSMART_HDR_ERR_MERGE -4         /* internal error */
#define PIXSMART_HDR_ERR_XML_PARSE -5     /* xml parse failure */

/* support info */
#define PIXSMART_HDR_MAX_MERGED_NUM 12    /* hdr maximum number of merged images */
#define PIXSMART_HDR_MAX_EV_NUM 3         /* maximum number of ev */
#define PIXSMART_HDR_MAX_MFNR_GROUP_NUM 2     /* maximum number of mfnr group */

#define SXS_HDR_API __attribute__((visibility ("default")))

typedef enum {
    PIXSMART_HDR_Format_NV21 = 0,
} PixSmartHdrFormat;

typedef enum {
    PIXSMART_HDR_LITE_TYPE_NOT = 0,         /* Not Lite */
    PIXSMART_HDR_LITE_TYPE_FAST = 1,        /* Lite: fast */
    PIXSMART_HDR_LITE_TYPE_ULTRAFAST = 2    /* Lite: ultra fast */
} PixSmartHdrLiteType;

typedef enum {
    PIXSMART_HDR_MODE_NORMAL = 0,
    PIXSMART_HDR_MODE_FAST = 1       /* MT6761 or MT6762 platform has better performance */
} PixSmartHdrMode;

typedef enum {
    PIXSMART_HDR_SCENE_OUTDOOR = 0,
    PIXSMART_HDR_SCENE_INDOOR = 1,
    PIXSMART_HDR_SCENE_NS = 2,
    PIXSMART_HDR_SCENE_NONE = PIXSMART_HDR_SCENE_OUTDOOR
} PixSmartHdrSceneType;

typedef enum {
    PIXSMART_HDR_FACE_UP = 0,             /* Face Up */
    PIXSMART_HDR_FACE_LEFT = 1,           /* Face Left */
    PIXSMART_HDR_FACE_DOWN = 2,           /* Face Down */
    PIXSMART_HDR_FACE_RIGHT = 3           /* Face Right */
} PixSmartFaceOrientation;

typedef struct {
    int mWidth;                 /* input image width, not include padding size */
    int mHeight;                /* input image height */
} PixSmartHdrInitParam;

typedef struct {
    int mNumInputImages;                /* number of input images */
    PixSmartHdrSceneType mSceneType;    /* refer to scene type */
    bool mIsMfnrMode;                   /* set true if capture with same EV, set false if capture with EV bracket */
    bool mHasFace;                      /* has face or not */
    PixSmartFaceOrientation mOrientation; /* refer to face orientation */
} PixSmartHdrMergeParam;

typedef struct {
    void * mDataY;               /* Head pointer of the Y image */
    void * mDataUv;              /* Head pointer of the UV image */
} PixSmartHdrImageYuvNv21;

typedef struct {
    int mY;      /* Y stride */
    int mUv;     /* UV stride */
} PixSmartHdrImageYuvNv21Stride;

typedef struct {
    int mWidth;                 /* width */
    int mHeight;                /* height */
    PixSmartHdrFormat mFormat;        /* format */
    PixSmartHdrImageYuvNv21 mNv21;    /* data */
    PixSmartHdrImageYuvNv21Stride mNv21Stride; /* stride */
} PixSmartHdrImage;

typedef void* PixSmartHdrHandle;

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif //PIXSMART_HDR_TYPE_DEF_H
