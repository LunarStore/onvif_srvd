/*
 --------------------------------------------------------------------------
 service_media.cpp

 Implementation of functions (methods) for the service:
 ONVIF media.wsdl server side
-----------------------------------------------------------------------------
*/

#include "soapMedia2BindingService.h"
#include "service_context.h"
#include "smacros.h"
#include "utils.h"

int Media2BindingService::GetServiceCapabilities(_tr2__GetServiceCapabilities *tr2__GetServiceCapabilities, _tr2__GetServiceCapabilitiesResponse &tr2__GetServiceCapabilitiesResponse) {
    UNUSED(tr2__GetServiceCapabilities);
    DEBUG_MSG("Media2: %s\n", __FUNCTION__);

    ACCESS_CONTROL(soap, AccessClassesType::PRE_AUTH);

    auto ctx = (ServiceContext*)soap->user;
    tr2__GetServiceCapabilitiesResponse.Capabilities = ctx->getMedia2ServiceCapabilities(soap);

    return SOAP_OK;
}

/// Web service operation 'GetProfiles' implementation, should return SOAP_OK or error code
int Media2BindingService::GetProfiles(_tr2__GetProfiles *tr2__GetProfiles, _tr2__GetProfilesResponse &tr2__GetProfilesResponse) {
    UNUSED(tr2__GetProfiles);
    DEBUG_MSG("Media2: %s\n", __FUNCTION__);

    ACCESS_CONTROL(soap, AccessClassesType::READ_MEDIA);

    auto ctx      = (ServiceContext*)soap->user;
    auto profiles = ctx->get_profiles();

    bool get_all_info = false;

    for (auto it : tr2__GetProfiles->Type) {
        if (it == MEDIA2_CFG_STR_ALL) {
            get_all_info = true;
            break;
        }
    }

    std::map<std::string, StreamProfile>::const_iterator profile_it = profiles.cend();

    if (tr2__GetProfiles->Token) {
        profile_it = profiles.find(*tr2__GetProfiles->Token);
    }

    if (profile_it != profiles.cend()) {
        if (get_all_info) {
            tr2__GetProfilesResponse.Profiles.push_back(profile_it->second.get_all_media_profile(soap));
        } else {
            tr2__GetProfilesResponse.Profiles.push_back(profile_it->second.get_media_profile(soap, tr2__GetProfiles->Type));
        }
    } else {
            // ALL
            for( auto& p : profiles ) {
                if (get_all_info) {
                    tr2__GetProfilesResponse.Profiles.push_back(p.second.get_all_media_profile(soap));
                } else {
                    tr2__GetProfilesResponse.Profiles.push_back(p.second.get_media_profile(soap, tr2__GetProfiles->Type));
                }
            }

    }

    return SOAP_OK;
}

/// Web service operation 'GetStreamUri' implementation, should return SOAP_OK or error code
int Media2BindingService::GetStreamUri(_tr2__GetStreamUri *tr2__GetStreamUri, _tr2__GetStreamUriResponse &tr2__GetStreamUriResponse) {
    DEBUG_MSG("Media2: %s   for profile:%s\n", __FUNCTION__, tr2__GetStreamUri->ProfileToken.c_str());

    ACCESS_CONTROL(soap, AccessClassesType::READ_MEDIA);

    int  ret      = SOAP_FAULT;
    auto ctx      = (ServiceContext*)soap->user;
    auto profiles = ctx->get_profiles();
    auto it       = profiles.find(tr2__GetStreamUri->ProfileToken);

    if( it != profiles.end() ) {
        tr2__GetStreamUriResponse.Uri = ctx->get_stream_uri(it->second.get_url(), htonl(soap->ip));
        ret                                = SOAP_OK;
    }

    return ret;
}

/// Web service operation 'GetSnapshotUri' implementation, should return SOAP_OK or error code
int Media2BindingService::GetSnapshotUri(_tr2__GetSnapshotUri *tr2__GetSnapshotUri, _tr2__GetSnapshotUriResponse &tr2__GetSnapshotUriResponse) {
    DEBUG_MSG("Media2: %s   for profile:%s\n", __FUNCTION__, tr2__GetSnapshotUri->ProfileToken.c_str());

    ACCESS_CONTROL(soap, AccessClassesType::READ_MEDIA);

    int ret       = SOAP_FAULT;
    auto ctx      = (ServiceContext*)soap->user;
    auto profiles = ctx->get_profiles();
    auto it       = profiles.find(tr2__GetSnapshotUri->ProfileToken);

    if( it != profiles.end() )
    {
        tr2__GetSnapshotUriResponse.Uri = ctx->get_stream_uri(it->second.get_snapurl(), htonl(soap->ip));
        ret                                  = SOAP_OK;
    }

    return ret;
}

/// Web service operation 'GetVideoSourceConfigurations' implementation, should return SOAP_OK or error code
int Media2BindingService::GetVideoSourceConfigurations(tr2__GetConfiguration *tr2__GetVideoSourceConfigurations, _tr2__GetVideoSourceConfigurationsResponse &tr2__GetVideoSourceConfigurationsResponse) {
    DEBUG_MSG("Media2: %s\n", __FUNCTION__);

    ACCESS_CONTROL(soap, AccessClassesType::READ_MEDIA);
    // to use ConfigurationToken
    auto ctx      = (ServiceContext*)soap->user;
    auto profiles = ctx->get_profiles();
    std::map<std::string, StreamProfile>::const_iterator profile_it = profiles.cend();
    
    if (tr2__GetVideoSourceConfigurations->ProfileToken) {
        profile_it = profiles.find(*tr2__GetVideoSourceConfigurations->ProfileToken);
    }

    if (profile_it != profiles.end()) {
        tr2__GetVideoSourceConfigurationsResponse.Configurations.emplace_back(profile_it->second.get_video_src_cnf(soap));
    } else {
        // response all
        for(auto& p : profiles) {
            tt__VideoSourceConfiguration *vsc = p.second.get_video_src_cnf(soap);
            tr2__GetVideoSourceConfigurationsResponse.Configurations.emplace_back(vsc);
        }
    }

    return SOAP_OK;
}
//

//
/// Web service operation 'GetVideoEncoderConfigurations' implementation, should return SOAP_OK or error code
int Media2BindingService::GetVideoEncoderConfigurations(tr2__GetConfiguration *tr2__GetVideoEncoderConfigurations, _tr2__GetVideoEncoderConfigurationsResponse &tr2__GetVideoEncoderConfigurationsResponse) {
    DEBUG_MSG("Media2: %s\n", __FUNCTION__);

    ACCESS_CONTROL(soap, AccessClassesType::READ_MEDIA);
    // to use ConfigurationToken
    auto ctx      = (ServiceContext*)soap->user;
    auto profiles = ctx->get_profiles();
    std::map<std::string, StreamProfile>::const_iterator profile_it = profiles.cend();
    
    if (tr2__GetVideoEncoderConfigurations->ProfileToken) {
        profile_it = profiles.find(*tr2__GetVideoEncoderConfigurations->ProfileToken);
    }

    if (profile_it != profiles.end()) {
        tr2__GetVideoEncoderConfigurationsResponse.Configurations.emplace_back(profile_it->second.get_video_enc2_cfg(soap));
    } else {
        // response all
        for(auto& p : profiles) {
            tt__VideoEncoder2Configuration *ve2c = p.second.get_video_enc2_cfg(soap);
            tr2__GetVideoEncoderConfigurationsResponse.Configurations.emplace_back(ve2c);
        }
    }

    return SOAP_OK;
}
//

//
/// Web service operation 'GetVideoEncoderInstances' implementation, should return SOAP_OK or error code
int Media2BindingService::GetVideoEncoderInstances(_tr2__GetVideoEncoderInstances *tr2__GetVideoEncoderInstances, _tr2__GetVideoEncoderInstancesResponse &tr2__GetVideoEncoderInstancesResponse) {
    UNUSED(tr2__GetVideoEncoderInstances);
    DEBUG_MSG("Media2: %s\n", __FUNCTION__);

    ACCESS_CONTROL(soap, AccessClassesType::READ_MEDIA);

    auto ctx                    = (ServiceContext*)soap->user;
    auto profiles               = ctx->get_profiles();
    int instancesNumber         = 3;
    int jpegInstancesNumber     = 0;
    int mpv4esInstancesNumber   = 0;
    int h264InstancesNumber     = 0;
    int h265InstancesNumber     = 0;
    int totalNumber             = 0;

    for(auto& p : profiles) {
        if (p.second.get_type2() == MEDIA2_CODEC_STR_JPEG) {
            jpegInstancesNumber += instancesNumber;
            totalNumber         += instancesNumber;
        } else if (p.second.get_type2() == MEDIA2_CODEC_STR_H264) {
            h264InstancesNumber += instancesNumber;
            totalNumber          += instancesNumber;
        } else if (p.second.get_type2() == MEDIA2_CODEC_STR_H265) {
            h265InstancesNumber += instancesNumber;
            totalNumber         += instancesNumber;
        } else if (p.second.get_type2() == MEDIA2_CODEC_STR_MPV4_ES) {
            mpv4esInstancesNumber += instancesNumber;
            totalNumber         += instancesNumber;
        }
    }

    auto info = soap_new_req_tr2__EncoderInstanceInfo(soap, totalNumber);

    tr2__EncoderInstance* codec = nullptr;
    
    codec = soap_new_req_tr2__EncoderInstance(soap, MEDIA2_CODEC_STR_JPEG, jpegInstancesNumber);
    if (codec)
        info->Codec.emplace_back(codec);

    codec = soap_new_req_tr2__EncoderInstance(soap, MEDIA2_CODEC_STR_H264, h264InstancesNumber);
    if (codec)
        info->Codec.emplace_back(codec);

    codec = soap_new_req_tr2__EncoderInstance(soap, MEDIA2_CODEC_STR_H265, h265InstancesNumber);
    if (codec)
        info->Codec.emplace_back(codec);

    codec = soap_new_req_tr2__EncoderInstance(soap, MEDIA2_CODEC_STR_MPV4_ES, mpv4esInstancesNumber);
    if (codec)
        info->Codec.emplace_back(codec);

    info->Total = totalNumber;

    tr2__GetVideoEncoderInstancesResponse.Info = info;
    return SOAP_OK;
}
//

SOAP_EMPTY_HANDLER(Media2BindingService, tr2, CreateProfile)
SOAP_EMPTY_HANDLER(Media2BindingService, tr2, AddConfiguration)
SOAP_EMPTY_HANDLER(Media2BindingService, tr2, RemoveConfiguration)
SOAP_EMPTY_HANDLER(Media2BindingService, tr2, DeleteProfile)
M2_REQ_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, GetAudioSourceConfigurations)
M2_REQ_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, GetAudioEncoderConfigurations)
M2_REQ_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, GetAnalyticsConfigurations)
M2_REQ_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, GetMetadataConfigurations)
M2_REQ_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, GetAudioOutputConfigurations)
M2_REQ_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, GetAudioDecoderConfigurations)
M2_RSP_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, SetVideoSourceConfiguration)
M2_RSP_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, SetVideoEncoderConfiguration)
M2_RSP_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, SetAudioSourceConfiguration)
M2_RSP_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, SetAudioEncoderConfiguration)
M2_RSP_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, SetMetadataConfiguration)
M2_RSP_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, SetAudioOutputConfiguration)
M2_RSP_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, SetAudioDecoderConfiguration)
M2_REQ_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, GetVideoSourceConfigurationOptions)
M2_REQ_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, GetVideoEncoderConfigurationOptions)
M2_REQ_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, GetAudioSourceConfigurationOptions)
M2_REQ_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, GetAudioEncoderConfigurationOptions)
M2_REQ_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, GetMetadataConfigurationOptions)
M2_REQ_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, GetAudioOutputConfigurationOptions)
M2_REQ_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, GetAudioDecoderConfigurationOptions)
M2_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, StartMulticastStreaming)
M2_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, StopMulticastStreaming)
SOAP_EMPTY_HANDLER(Media2BindingService, tr2, SetSynchronizationPoint)
SOAP_EMPTY_HANDLER(Media2BindingService, tr2, GetVideoSourceModes)
SOAP_EMPTY_HANDLER(Media2BindingService, tr2, SetVideoSourceMode)
SOAP_EMPTY_HANDLER(Media2BindingService, tr2, GetOSDs) 
SOAP_EMPTY_HANDLER(Media2BindingService, tr2, GetOSDOptions)
M2_RSP_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, SetOSD)
SOAP_EMPTY_HANDLER(Media2BindingService, tr2, CreateOSD)
M2_RSP_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, DeleteOSD)
SOAP_EMPTY_HANDLER(Media2BindingService, tr2, GetMasks)
SOAP_EMPTY_HANDLER(Media2BindingService, tr2, GetMaskOptions)
M2_RSP_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, SetMask) 
SOAP_EMPTY_HANDLER(Media2BindingService, tr2, CreateMask)
M2_RSP_SOAP_EMPTY_HANDLER(Media2BindingService, tr2, DeleteMask)
SOAP_EMPTY_HANDLER(Media2BindingService, tr2, GetWebRTCConfigurations)
SOAP_EMPTY_HANDLER(Media2BindingService, tr2, SetWebRTCConfigurations)
