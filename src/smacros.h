/*
 * smacros.h
 *
 *
 * version 1.2
 *
 *
 * BSD 3-Clause License
 *
 * Copyright (c) 2015, Koynov Stas - skojnov@yandex.ru
 *
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice, this
 *    list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its
 *    contributors may be used to endorse or promote products derived from
 *    this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 *
 * more details see https://github.com/KoynovStas/smacros
 */

#ifndef SMACROS_H
#define SMACROS_H




#include "stdsoap2.h"
#include "utils.h"

#define UNUSED(var)  (void)var



#ifdef  __cplusplus
    #define  EXTERN_PREFIX extern "C"
#else
    #define  EXTERN_PREFIX extern
#endif



#define BIT_FLAG(num_bit)           (1ull << (num_bit))


#define SET_BIT(reg, num_bit)       ( (reg) |=  (1ull << (num_bit)) )
#define CLR_BIT(reg, num_bit)       ( (reg) &= ~(1ull << (num_bit)) )
#define INV_BIT(reg, num_bit)       ( (reg) ^=  (1ull << (num_bit)) )


#define SET_FLAG(reg, flags)        ( (reg) |=  (flags) )
#define CLR_FLAG(reg, flags)        ( (reg) &= ~(flags) )
#define INV_FLAG(reg, flags)        ( (reg) ^=  (flags) )


#define CHECK_FLAG_ALL( reg, flags) ( ((reg) & (flags)) == (flags) ) //Checks if all bits are set to 1
#define CHECK_FLAG_ANY( reg, flags) ( ((reg) & (flags)) != 0       ) //Checks if any bits are set to 1
#define CHECK_FLAG_NONE(reg, flags) ( ((reg) & (flags)) == 0       ) //Checks if none of the bits are set to 1


#define MODIFY_REG(reg, clear_mask, set_mask)  ( (reg) = (((reg) & ~(clear_mask)) | (set_mask)) )



//The count of elements in the array.
#define COUNT_ELEMENTS(array) (sizeof(array) / sizeof(array[0]))



#define DEF_TO_STR_(text) #text
#define DEF_TO_STR(arg) DEF_TO_STR_(arg)



// align must be a power of two.
// Alignment takes place upwards.
#define ALIGNMENT(val, align)  ( ((val) + (align)) & ~( (align) - 1) )



#define FREE_AND_NULL(        ptr_var)  ({ free     (ptr_var); ptr_var = NULL; })
#define DELETE_AND_NULL(      ptr_var)  ({ delete   (ptr_var); ptr_var = NULL; })
#define DELETE_ARRAY_AND_NULL(ptr_var)  ({ delete [](ptr_var); ptr_var = NULL; })

// #define DEBUG

// #ifdef  DEBUG
//         #include <stdio.h>

//         #define  DEBUG_MSG(...)       printf(__VA_ARGS__)
//         #define  FDEBUG_MSG(fp, ...) fprintf(fp, __VA_ARGS__)

//         define 
// #else
//         #define  DEBUG_MSG(...)       ({})
//         #define  FDEBUG_MSG(fp, ...)  ({})
// #endif


#define MEDIA_CUSTOM_CODEC_STR_JPEG "JPEG"
#define MEDIA_CUSTOM_CODEC_STR_MPEG4 "MPEG4"
#define MEDIA_CUSTOM_CODEC_STR_H264 "H264"
#define MEDIA_CUSTOM_CODEC_STR_H265 "H265"
#define MEDIA_CUSTOM_CODEC_STR_MPV4_ES "MPV4_ES"

/**
 * reference:
 * enum class tt__VideoEncodingMimeNames {
 *  JPEG = 0,
 *  MPV4_ES = 1,
 *  H264 = 2,
 *  H265 = 3
 * };
 * 
 */
#define MEDIA2_CODEC_STR_JPEG "JPEG"
#define MEDIA2_CODEC_STR_H264 "H264"
#define MEDIA2_CODEC_STR_H265 "H265"
#define MEDIA2_CODEC_STR_MPV4_ES "MPV4_ES"

/**
 * reference:
 * enum class tr2__ConfigurationEnumeration {
 *  All = 0,
 *  VideoSource = 1,
 *  VideoEncoder = 2,
 *  AudioSource = 3,
 *  AudioEncoder = 4,
 *  AudioOutput = 5,
 *  AudioDecoder = 6,
 *  Metadata = 7,
 *  Analytics = 8,
 *  PTZ = 9,
 *  Receiver = 10
 * };
 */
#define MEDIA2_CFG_STR_ALL "All"
#define MEDIA2_CFG_STR_VIDEOSOURCE "VideoSource"
#define MEDIA2_CFG_STR_VIDEOENCODER "VideoEncoder"
#define MEDIA2_CFG_STR_PTZ "PTZ"


#define STREAM_TYPE_DUAL_SPECTRUM_STR "dual_spectrum"
#define STREAM_TYPE_ULTRA_WIDE_SPECTRUM "ultra_wide_spectrum"

extern int log_level__;


#define LOG_LEVEL_ERROR 0
#define LOG_LEVEL_WARN 1
#define LOG_LEVEL_INFO 2
#define LOG_LEVEL_DEBUG 3

#ifndef LOG_TAG
#define LOG_TAG "ONVIF_SERVER"
#endif // LOG_TAG

#define INFO_MSG(format, ...)                                                   \
  do {                                                                          \
    if (log_level__ < LOG_LEVEL_INFO)                                           \
      break;                                                                    \
    fprintf(stderr, "[%s] [INFO] [%s]:" format, LOG_TAG, __FUNCTION__,                   \
            ##__VA_ARGS__);                                                     \
  } while (0)

#define WARN_MSG(format, ...)                                                   \
  do {                                                                          \
    if (log_level__ < LOG_LEVEL_WARN)                                           \
      break;                                                                    \
    fprintf(stderr, "[%s] [WARN] [%s]:" format, LOG_TAG, __FUNCTION__,                   \
            ##__VA_ARGS__);                                                     \
  } while (0)

#define ERROR_MSG(format, ...)                                                  \
  do {                                                                          \
    if (log_level__ < LOG_LEVEL_ERROR)                                          \
      break;                                                                    \
    fprintf(stderr, "[%s] [ERROR] [%s]:" format, LOG_TAG, __FUNCTION__,                   \
            ##__VA_ARGS__);                                                     \
  } while (0)

#define DEBUG_MSG(format, ...)                                                  \
  do {                                                                          \
    if (log_level__ < LOG_LEVEL_DEBUG)                                          \
      break;                                                                    \
    fprintf(stderr, "[%s] [DEBUG] [%s]:" format, LOG_TAG, __FUNCTION__,                   \
            ##__VA_ARGS__);                                                     \
  } while (0)

/*
 * gSOAP generate a lot of handlers(callbacks) for ONVIF
 * Most of them are empty. Almost everyone takes two arguments,
 * the second is named the first_name + Response.
 * This macro allows you to write the basic behavior in one line:
 * Disable the compiler warning about unused arguments and
 * display a message for the Debug mode.
 */
#define SOAP_REQ_ARG(_prefix, _handler) _prefix##__##_handler
#define SOAP_RSP_ARG(_prefix, _handler) _prefix##__##_handler##Response
#define SOAP_EMPTY_HANDLER(_class, _prefix, _handler)                       \
int _class::_handler(                                                       \
        _##_prefix##__##_handler           *SOAP_REQ_ARG(_prefix, _handler),\
        _##_prefix##__##_handler##Response &SOAP_RSP_ARG(_prefix, _handler))\
    {                                                                       \
        UNUSED(SOAP_REQ_ARG(_prefix, _handler));                            \
        UNUSED(SOAP_RSP_ARG(_prefix, _handler));                            \
        DEBUG_MSG(#_class ": %s\n", __FUNCTION__);                          \
        soap_wsse_delete_Security(soap);                                    \
        return SOAP_OK;                                                     \
    }

  #define M2_REQ_SOAP_REQ_ARG(_prefix, _handler) _prefix##__##_handler
  #define M2_REQ_SOAP_RSP_ARG(_prefix, _handler) _prefix##__##_handler##Response
  #define M2_REQ_SOAP_EMPTY_HANDLER(_class, _prefix, _handler)                       \
  int _class::_handler(                                                       \
          tr2__GetConfiguration           *M2_REQ_SOAP_REQ_ARG(_prefix, _handler),\
          _##_prefix##__##_handler##Response &M2_REQ_SOAP_RSP_ARG(_prefix, _handler))\
      {                                                                       \
          UNUSED(M2_REQ_SOAP_REQ_ARG(_prefix, _handler));                            \
          UNUSED(M2_REQ_SOAP_RSP_ARG(_prefix, _handler));                            \
          DEBUG_MSG(#_class ": %s\n", __FUNCTION__);                          \
          soap_wsse_delete_Security(soap);                                    \
          return SOAP_OK;                                                     \
      }

#define M2_RSP_SOAP_REQ_ARG(_prefix, _handler) _prefix##__##_handler
#define M2_RSP_SOAP_RSP_ARG(_prefix, _handler) _prefix##__##_handler##Response
#define M2_RSP_SOAP_EMPTY_HANDLER(_class, _prefix, _handler)                       \
int _class::_handler(                                                       \
        _##_prefix##__##_handler           *M2_RSP_SOAP_REQ_ARG(_prefix, _handler),\
        tr2__SetConfigurationResponse &M2_RSP_SOAP_RSP_ARG(_prefix, _handler))\
    {                                                                       \
        UNUSED(M2_RSP_SOAP_REQ_ARG(_prefix, _handler));                            \
        UNUSED(M2_RSP_SOAP_RSP_ARG(_prefix, _handler));                            \
        DEBUG_MSG(#_class ": %s\n", __FUNCTION__);                          \
        soap_wsse_delete_Security(soap);                                    \
        return SOAP_OK;                                                     \
    }

#define M2_SOAP_REQ_ARG(_prefix, _handler) _prefix##__##_handler
#define M2_SOAP_RSP_ARG(_prefix, _handler) _prefix##__##_handler##Response
#define M2_SOAP_EMPTY_HANDLER(_class, _prefix, _handler)                       \
int _class::_handler(                                                       \
        tr2__StartStopMulticastStreaming           *M2_SOAP_REQ_ARG(_prefix, _handler),\
        tr2__SetConfigurationResponse &M2_SOAP_RSP_ARG(_prefix, _handler))\
    {                                                                       \
        UNUSED(M2_SOAP_REQ_ARG(_prefix, _handler));                            \
        UNUSED(M2_SOAP_RSP_ARG(_prefix, _handler));                            \
        DEBUG_MSG(#_class ": %s\n", __FUNCTION__);                          \
        soap_wsse_delete_Security(soap);                                    \
        return SOAP_OK;                                                     \
    }

#define ACCESS_CONTROL(soap, access_classes)                                            \
    do                                                                                  \
    {                                                                                   \
        if (onvif_access_control(soap, access_classes) != SOAP_OK)                      \
            return 401;                                                                 \
    } while (0);


// for system device info
#define ONVIF_SRVD_DB_SYS_DEVINFO_NAME "name"
#define ONVIF_SRVD_DB_SYS_DEVINFO_VLAUE "value"



// for system scopes table
#define ONVIF_SRVD_DB_SYSTEM_SCOPES_SCOPE_ITEM "sScopeItem"
#define ONVIF_SRVD_DB_SYSTEM_SCOPES_SCOPE_DEF "iScopeDef"

// for video table
#define ONVIF_SRVD_DB_VIDEO_STREAM_TYPE "sStreamType"
#define ONVIF_SRVD_DB_VIDEO_OUTPUT_DATA_TYPE "sOutputDataType"

#define ONVIF_SRVD_DB_VIDEO_STREAM_TYPE_MAIN_STREAM "mainStream"
#define ONVIF_SRVD_DB_VIDEO_STREAM_TYPE_SUB_STREAM "subStream"
#define ONVIF_SRVD_DB_VIDEO_OUTPUT_DATA_TYPE_H264 "H.264"
#define ONVIF_SRVD_DB_VIDEO_OUTPUT_DATA_TYPE_H265 "H.265"

#endif //SMACROS_H
