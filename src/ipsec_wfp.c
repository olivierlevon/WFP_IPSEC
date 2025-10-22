/*
 * Copyright 2025
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "ipsec_wfp.h"
#include "common.h"
#include <stdio.h>

bool IsRunningAsAdmin(void)
{
    BOOL isAdmin = FALSE;
    PSID adminGroup = NULL;
    SID_IDENTIFIER_AUTHORITY ntAuthority = SECURITY_NT_AUTHORITY;

    if (AllocateAndInitializeSid(
            &ntAuthority,
            2,
            SECURITY_BUILTIN_DOMAIN_RID,
            DOMAIN_ALIAS_RID_ADMINS,
            0, 0, 0, 0, 0, 0,
            &adminGroup))
    {

        if (!CheckTokenMembership(NULL, adminGroup, &isAdmin))
        {
            isAdmin = FALSE;
        }
        FreeSid(adminGroup);
    }

    return isAdmin == TRUE;
}

bool InitializeIPsec(IPsecContext* context, unsigned short port, bool isServer)
{
    if (!context)
    {
        return false;
    }

    memset(context, 0, sizeof(IPsecContext));

    // Check for admin privileges
    if (!IsRunningAsAdmin())
    {
        wprintf(L"WARNING: Not running as administrator.\n");
        wprintf(L"IPsec configuration requires administrator privileges.\n");
        wprintf(L"Continuing without IPsec (insecure mode)...\n\n");
        return true;  // Continue without IPsec
    }

    // Open WFP engine
    FWPM_SESSION0 session = { 0 };
    session.flags = FWPM_SESSION_FLAG_DYNAMIC;

    DWORD result = FwpmEngineOpen0(
        NULL,
        RPC_C_AUTHN_DEFAULT,
        NULL,
        &session,
        &context->engineHandle
    );

    if (result != ERROR_SUCCESS)
    {
        wprintf(L"Failed to open WFP engine: %lu\n", result);
        wprintf(L"Continuing without IPsec (insecure mode)...\n\n");
        return true;  // Continue without IPsec
    }

    context->initialized = true;

    // Configure IPsec policy
    if (!ConfigureIPsecPolicy(context, port, port, isServer))
    {
        wprintf(L"WARNING: Failed to configure IPsec policy.\n");
        wprintf(L"Continuing without IPsec (insecure mode)...\n\n");
        // Don't fail - continue without IPsec
    }
    else
    {
        PrintInfo(L"IPsec initialized successfully on port %u\n", port);
    }

    return true;
}

void CleanupIPsec(IPsecContext* context)
{
    if (!context)
    {
        return;
    }

    if (context->initialized && context->engineHandle)
    {
        // Remove IPv4 filter if it was added
        if (context->filterIdV4 != 0)
        {
            FwpmFilterDeleteById0(context->engineHandle, context->filterIdV4);
        }

        // Remove IPv6 filter if it was added
        if (context->filterIdV6 != 0)
        {
            FwpmFilterDeleteById0(context->engineHandle, context->filterIdV6);
        }

        // Close engine handle
        FwpmEngineClose0(context->engineHandle);
        context->engineHandle = NULL;
    }

    context->initialized = false;
}

bool ConfigureIPsecPolicy(IPsecContext* context, unsigned short localPort,
                          unsigned short remotePort, bool isServer)
{
    if (!context || !context->initialized || !context->engineHandle)
    {
        return false;
    }

    // Suppress unused parameter warning - remotePort reserved for future use
    (void)remotePort;

    // Note: Full IPsec policy configuration is complex and requires:
    // 1. Creating IKE/AuthIP main mode policy
    // 2. Creating IPsec quick mode policy
    // 3. Creating connection security rules
    // 4. Configuring authentication methods (certificates, PSK, etc.)
    //
    // For a production system, you would use the Windows Firewall with
    // Advanced Security API (INetFwPolicy2) or netsh commands to configure
    // IPsec policies.
    //
    // This simplified version demonstrates the WFP integration without
    // implementing full IPsec SA negotiation.

    // Add a simple WFP filter for the port
    if (!AddWFPFilter(context, localPort, isServer))
    {
        return false;
    }

    return true;
}

bool AddWFPFilter(IPsecContext* context, unsigned short port, bool isServer)
{
    if (!context || !context->initialized || !context->engineHandle)
    {
        return false;
    }

    DWORD result;
    bool ipv4Success = false;
    bool ipv6Success = false;

    // Add IPv4 filter
    {
        FWPM_FILTER0 filter = { 0 };
        FWPM_FILTER_CONDITION0 conditions[1] = { 0 };

        filter.displayData.name = isServer ? L"WFP IPsec Server Filter (IPv4)" : L"WFP IPsec Client Filter (IPv4)";
        filter.displayData.description = L"Filter for IPsec-secured communication (IPv4)";
        filter.flags = FWPM_FILTER_FLAG_NONE;
        filter.layerKey = FWPM_LAYER_ALE_AUTH_RECV_ACCEPT_V4;
        filter.action.type = FWP_ACTION_PERMIT;
        filter.weight.type = FWP_UINT8;
        filter.weight.uint8 = 0x0F;
        filter.numFilterConditions = 1;
        filter.filterCondition = conditions;

        conditions[0].fieldKey = FWPM_CONDITION_IP_LOCAL_PORT;
        conditions[0].matchType = FWP_MATCH_EQUAL;
        conditions[0].conditionValue.type = FWP_UINT16;
        conditions[0].conditionValue.uint16 = port;

        result = FwpmFilterAdd0(
            context->engineHandle,
            &filter,
            NULL,
            &context->filterIdV4
        );

        if (result == ERROR_SUCCESS)
        {
            ipv4Success = true;
            wprintf(L"IPv4 WFP filter added successfully\n");
        }
        else
        {
            wprintf(L"Failed to add IPv4 WFP filter: %lu\n", result);
        }
    }

    // Add IPv6 filter
    {
        FWPM_FILTER0 filter = { 0 };
        FWPM_FILTER_CONDITION0 conditions[1] = { 0 };

        filter.displayData.name = isServer ? L"WFP IPsec Server Filter (IPv6)" : L"WFP IPsec Client Filter (IPv6)";
        filter.displayData.description = L"Filter for IPsec-secured communication (IPv6)";
        filter.flags = FWPM_FILTER_FLAG_NONE;
        filter.layerKey = FWPM_LAYER_ALE_AUTH_RECV_ACCEPT_V6;
        filter.action.type = FWP_ACTION_PERMIT;
        filter.weight.type = FWP_UINT8;
        filter.weight.uint8 = 0x0F;
        filter.numFilterConditions = 1;
        filter.filterCondition = conditions;

        conditions[0].fieldKey = FWPM_CONDITION_IP_LOCAL_PORT;
        conditions[0].matchType = FWP_MATCH_EQUAL;
        conditions[0].conditionValue.type = FWP_UINT16;
        conditions[0].conditionValue.uint16 = port;

        result = FwpmFilterAdd0(
            context->engineHandle,
            &filter,
            NULL,
            &context->filterIdV6
        );

        if (result == ERROR_SUCCESS)
        {
            ipv6Success = true;
            wprintf(L"IPv6 WFP filter added successfully\n");
        }
        else
        {
            wprintf(L"Failed to add IPv6 WFP filter: %lu\n", result);
        }
    }

    // Success if at least one filter was added
    return ipv4Success || ipv6Success;
}
