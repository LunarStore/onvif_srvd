#include "soapwsddService.h"
#include "service_context.h"
#include "smacros.h"
#include "wsddapi.h"
#include <iostream>
#include "utils.h"

   //
/// Web service one-way operation 'Hello' implementation, should return value of send_Hello_empty_response() to send HTTP Accept acknowledgment, or return an error code, or return SOAP_OK to immediately return without sending an HTTP response message
int wsddService::Hello(struct wsdd__HelloType *wsdd__Hello) {
    if (!wsdd__Hello) {
        return SOAP_ERR;
    }

    DEBUG_MSG("Received Hello from device:\n");
    if (wsdd__Hello->wsa__EndpointReference.Address) {
        DEBUG_MSG("  Address: %s\n", wsdd__Hello->wsa__EndpointReference.Address);
    }
    if (!wsdd__Hello->XAddrs) {
        DEBUG_MSG("  XAddrs: %s\n", wsdd__Hello->XAddrs);
    }

    return send_Hello_empty_response();
}

//
/// Web service one-way operation 'Bye' implementation, should return value of send_Bye_empty_response() to send HTTP Accept acknowledgment, or return an error code, or return SOAP_OK to immediately return without sending an HTTP response message
int wsddService::Bye(struct wsdd__ByeType *wsdd__Bye) {
    if (!wsdd__Bye) {
        return SOAP_ERR;
    }

    DEBUG_MSG("Received Bye from device:\n");
    if (wsdd__Bye->wsa__EndpointReference.Address) {
        DEBUG_MSG("  Address: %s\n", wsdd__Bye->wsa__EndpointReference.Address);
    }

    return send_Bye_empty_response();
}

#define INFO_LENGTH 255
#define SMALL_INFO_LENGTH 255
//
/// Web service one-way operation 'Probe' implementation, should return value of send_Probe_empty_response() to send HTTP Accept acknowledgment, or return an error code, or return SOAP_OK to immediately return without sending an HTTP response message
int wsddService::Probe(struct wsdd__ProbeType *wsdd__Probe) {

    if (!wsdd__Probe) {
        return SOAP_ERR;
    }

	DEBUG_MSG("wsddService::Probe\n");
	const char *_IPAddr = nullptr;
	wsdd__ProbeMatchesType ProbeMatches;

    struct wsdd_param_t *wsdd_param = (struct wsdd_param_t *)soap->user;

    if(!wsdd_param)
        return SOAP_WSDD_ADHOC;

	ProbeMatches.ProbeMatch = (struct wsdd__ProbeMatchType *)soap_malloc(soap, sizeof(struct wsdd__ProbeMatchType));
	ProbeMatches.ProbeMatch->XAddrs = (char *)soap_malloc(soap, sizeof(char) * INFO_LENGTH);
	ProbeMatches.ProbeMatch->Types = (char *)soap_malloc(soap, sizeof(char) * INFO_LENGTH);
	ProbeMatches.ProbeMatch->Scopes = (struct wsdd__ScopesType*)soap_malloc(soap,sizeof(struct wsdd__ScopesType));
	ProbeMatches.ProbeMatch->wsa__EndpointReference.ReferenceProperties = (struct wsa__ReferencePropertiesType*)soap_malloc(soap,sizeof(struct wsa__ReferencePropertiesType));
	ProbeMatches.ProbeMatch->wsa__EndpointReference.ReferenceParameters = (struct wsa__ReferenceParametersType*)soap_malloc(soap,sizeof(struct wsa__ReferenceParametersType));
	ProbeMatches.ProbeMatch->wsa__EndpointReference.ServiceName = (struct wsa__ServiceNameType*)soap_malloc(soap,sizeof(struct wsa__ServiceNameType));
	ProbeMatches.ProbeMatch->wsa__EndpointReference.PortType = (char **)soap_malloc(soap, sizeof(char *) * SMALL_INFO_LENGTH);
	ProbeMatches.ProbeMatch->wsa__EndpointReference.__any = (char **)soap_malloc(soap, sizeof(char*) * SMALL_INFO_LENGTH);
	ProbeMatches.ProbeMatch->wsa__EndpointReference.__anyAttribute = (char *)soap_malloc(soap, sizeof(char) * SMALL_INFO_LENGTH);
	ProbeMatches.ProbeMatch->wsa__EndpointReference.Address = (char *)soap_malloc(soap, sizeof(char) * INFO_LENGTH);
    
	// sprintf(_IPAddr, "http://%d.%d.%d.%d:%d/onvif/device_service", 192, 168, 0, 125, 1000);
    _IPAddr = get_xaddr(wsdd_param);
	ProbeMatches.__sizeProbeMatch = 1;
	ProbeMatches.ProbeMatch->Scopes->__item =(char *)soap_malloc(soap, 1024);
	memset(ProbeMatches.ProbeMatch->Scopes->__item,0,sizeof(ProbeMatches.ProbeMatch->Scopes->__item));	
 
	//Scopes MUST BE
	strcat(ProbeMatches.ProbeMatch->Scopes->__item, "onvif://www.onvif.org/type/NetworkVideoTransmitter");
 
	ProbeMatches.ProbeMatch->Scopes->MatchBy = NULL;
	strcpy(ProbeMatches.ProbeMatch->XAddrs, _IPAddr);
	strcpy(ProbeMatches.ProbeMatch->Types, wsdd__Probe->Types);
	DEBUG_MSG("wsdd__Probe->Types=%s\n",wsdd__Probe->Types);
	ProbeMatches.ProbeMatch->MetadataVersion = 1;
	// option
	ProbeMatches.ProbeMatch->wsa__EndpointReference.ReferenceProperties->__size = 0;
	ProbeMatches.ProbeMatch->wsa__EndpointReference.ReferenceProperties->__any = NULL;
	ProbeMatches.ProbeMatch->wsa__EndpointReference.ReferenceParameters->__size = 0;
	ProbeMatches.ProbeMatch->wsa__EndpointReference.ReferenceParameters->__any = NULL;
	
	ProbeMatches.ProbeMatch->wsa__EndpointReference.PortType[0] = (char *)soap_malloc(soap, sizeof(char) * SMALL_INFO_LENGTH);
	// option
	strcpy(ProbeMatches.ProbeMatch->wsa__EndpointReference.PortType[0], "ttl");
	ProbeMatches.ProbeMatch->wsa__EndpointReference.ServiceName->__item = NULL;
	ProbeMatches.ProbeMatch->wsa__EndpointReference.ServiceName->PortName = NULL;
	ProbeMatches.ProbeMatch->wsa__EndpointReference.ServiceName->__anyAttribute = NULL;
	ProbeMatches.ProbeMatch->wsa__EndpointReference.__any[0] = (char *)soap_malloc(soap, sizeof(char) * SMALL_INFO_LENGTH);
	strcpy(ProbeMatches.ProbeMatch->wsa__EndpointReference.__any[0], "Any");
	strcpy(ProbeMatches.ProbeMatch->wsa__EndpointReference.__anyAttribute, "Attribute");
	ProbeMatches.ProbeMatch->wsa__EndpointReference.__size = 0;
	strcpy(ProbeMatches.ProbeMatch->wsa__EndpointReference.Address, wsdd_param->endpoint);
 
	soap->header->wsa__To = (char*)"http://schemas.xmlsoap.org/ws/2004/08/addressing/role/anonymous";
	soap->header->wsa__Action = (char*)"http://schemas.xmlsoap.org/ws/2005/04/discovery/ProbeMatches";
	soap->header->wsa__RelatesTo = (struct wsa__Relationship*)soap_malloc(soap, sizeof(struct wsa__Relationship));
	//it's here
	soap->header->wsa__RelatesTo->__item = soap->header->wsa__MessageID;
	soap->header->wsa__RelatesTo->RelationshipType = NULL;
	soap->header->wsa__RelatesTo->__anyAttribute = NULL;
 
	soap->header->wsa__MessageID = soap_strdup(soap, soap_rand_uuid(soap, "uuid:"));

    /* send over current socket as HTTP OK response: */
    soap_send___wsdd__ProbeMatches(soap, "http://", NULL, &ProbeMatches);
	return SOAP_OK;
}

//
/// Web service one-way operation 'ProbeMatches' implementation, should return value of send_ProbeMatches_empty_response() to send HTTP Accept acknowledgment, or return an error code, or return SOAP_OK to immediately return without sending an HTTP response message
int wsddService::ProbeMatches(struct wsdd__ProbeMatchesType *wsdd__ProbeMatches) {
    DEBUG_MSG("wsddService::ProbeMatches\n");
    if (!wsdd__ProbeMatches) {
        return SOAP_ERR;
    }
    return send_ProbeMatches_empty_response();
}

/// Web service one-way operation 'Resolve' implementation, should return value of send_Resolve_empty_response() to send HTTP Accept acknowledgment, or return an error code, or return SOAP_OK to immediately return without sending an HTTP response message
int wsddService::Resolve(struct wsdd__ResolveType *wsdd__Resolve) {
    DEBUG_MSG("wsddService::ResolveMatches\n");
    if (!wsdd__Resolve) {
        return SOAP_ERR;
    }

    return send_Resolve_empty_response();
}

/// Web service one-way operation 'ResolveMatches' implementation, should return value of send_ResolveMatches_empty_response() to send HTTP Accept acknowledgment, or return an error code, or return SOAP_OK to immediately return without sending an HTTP response message
int wsddService::ResolveMatches(struct wsdd__ResolveMatchesType *wsdd__ResolveMatches) {
    DEBUG_MSG("wsddService::ResolveMatches\n");
    if (!wsdd__ResolveMatches) {
        return SOAP_ERR;
    }
    return send_ResolveMatches_empty_response();
}

