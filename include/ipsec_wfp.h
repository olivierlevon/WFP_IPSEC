/**
 * @file ipsec_wfp.h
 * @brief IPsec and Windows Filtering Platform (WFP) integration
 * @author WFP_IPSEC Project
 * @version 1.0.0
 * @date 2025
 * @copyright Copyright 2025 - Licensed under Apache License 2.0
 *
 * This file provides IPsec policy configuration and Windows Filtering Platform
 * integration for secure network communication. It handles WFP engine management,
 * filter creation for both IPv4 and IPv6, and administrator privilege checking.
 *
 * @section overview Overview
 * The WFP is a set of APIs that allow applications to filter and modify network
 * traffic at various layers of the Windows network stack. This module uses WFP to:
 * - Create filters for specific ports
 * - Enable IPsec transport mode
 * - Support both IPv4 and IPv6
 *
 * @section requirements Requirements
 * - Administrator privileges (for WFP engine access and filter creation)
 * - Windows 10 or later
 * - Base Filtering Engine (BFE) service running
 *
 * @section security Security Considerations
 * - Requires elevated privileges (administrator)
 * - Uses dynamic sessions (filters removed on application exit)
 * - Operates at ALE_AUTH_RECV_ACCEPT layer for both IPv4 and IPv6
 */

#ifndef IPSEC_WFP_H
#define IPSEC_WFP_H

#ifndef _WINSOCKAPI_
#define _WINSOCKAPI_   /* Prevent inclusion of winsock.h in windows.h */
#endif

#include <windows.h>
#include <fwpmu.h>
#include <stdbool.h>

#pragma comment(lib, "fwpuclnt.lib")

/** @defgroup ipsec IPsec/WFP Management
 * @brief IPsec policy and Windows Filtering Platform functions
 * @{
 */

/**
 * @brief IPsec context structure
 *
 * Maintains the state of IPsec and WFP configuration for a session.
 * Stores handles and IDs necessary for cleanup and management.
 *
 * @struct IPsecContext
 */
typedef struct {
    /** @brief Handle to the WFP engine (FwpmEngineOpen0) */
    HANDLE engineHandle;

    /** @brief IPv4 filter ID (for cleanup) */
    UINT64 filterIdV4;

    /** @brief IPv6 filter ID (for cleanup) */
    UINT64 filterIdV6;

    /** @brief Callout ID (reserved for future use) */
    UINT64 calloutId;

    /** @brief Initialization status flag */
    bool initialized;
} IPsecContext;

/**
 * @brief Initialize IPsec and Windows Filtering Platform
 *
 * Opens a WFP engine session and configures IPsec policies for the specified port.
 * If administrator privileges are not available, continues without IPsec (insecure mode).
 *
 * The function performs the following steps:
 * 1. Checks for administrator privileges
 * 2. Opens a dynamic WFP session
 * 3. Configures IPsec transport mode policies
 * 4. Adds WFP filters for IPv4 and IPv6
 *
 * @param[out] context IPsec context structure to initialize
 * @param[in] port Port number for IPsec policy and WFP filters
 * @param[in] isServer true for server mode, false for client mode
 *
 * @return true on success or graceful degradation, false on critical failure
 * @retval true IPsec initialized or continuing without IPsec
 * @retval false Context is NULL
 *
 * @see CleanupIPsec()
 * @see IsRunningAsAdmin()
 * @note Without admin privileges, runs in insecure mode (no IPsec)
 * @warning Requires administrator privileges for full IPsec functionality
 */
bool InitializeIPsec(IPsecContext* context, unsigned short port, bool isServer);

/**
 * @brief Cleanup IPsec and WFP resources
 *
 * Removes all WFP filters (IPv4 and IPv6) and closes the WFP engine handle.
 * Safe to call even if initialization was partial or failed.
 *
 * @param[in,out] context IPsec context to cleanup (zeroed after cleanup)
 *
 * @see InitializeIPsec()
 * @note Safe to call with NULL context or uninitialized context
 * @note Filters are automatically removed due to dynamic session
 */
void CleanupIPsec(IPsecContext* context);

/**
 * @brief Check if current process has administrator privileges
 *
 * Queries the current process token to determine if it belongs to the
 * Administrators group. Used to check if IPsec operations are permitted.
 *
 * @return true if running as administrator, false otherwise
 * @retval true Process has administrator privileges
 * @retval false Process is running as a standard user
 *
 * @note Uses CheckTokenMembership() with DOMAIN_ALIAS_RID_ADMINS
 * @see InitializeIPsec()
 */
bool IsRunningAsAdmin(void);

/**
 * @brief Configure IPsec transport mode policy
 *
 * Configures IPsec transport mode for the specified ports. This is a simplified
 * implementation that adds WFP filters. Full IPsec SA negotiation would require
 * additional IKE/AuthIP configuration.
 *
 * @param[in] context Initialized IPsec context
 * @param[in] localPort Local port number
 * @param[in] remotePort Remote port number (currently same as localPort)
 * @param[in] isServer true for server, false for client
 *
 * @return true on success, false on failure
 * @retval true IPsec policy configured successfully
 * @retval false Context invalid or filter addition failed
 *
 * @see AddWFPFilter()
 * @note Current implementation focuses on WFP filter setup
 * @warning Full IPsec requires additional configuration beyond this function
 */
bool ConfigureIPsecPolicy(IPsecContext* context, unsigned short localPort,
                          unsigned short remotePort, bool isServer);

/**
 * @brief Add WFP filters for IPv4 and IPv6
 *
 * Creates WFP filters at the ALE_AUTH_RECV_ACCEPT layer for both IPv4 and IPv6.
 * Filters permit traffic on the specified port. Filter IDs are stored in the
 * context for cleanup.
 *
 * Layers used:
 * - FWPM_LAYER_ALE_AUTH_RECV_ACCEPT_V4 (IPv4)
 * - FWPM_LAYER_ALE_AUTH_RECV_ACCEPT_V6 (IPv6)
 *
 * @param[in,out] context Initialized IPsec context (filter IDs stored here)
 * @param[in] port Port number to filter
 * @param[in] isServer true for server filter, false for client filter
 *
 * @return true if at least one filter was added, false if both failed
 * @retval true IPv4 and/or IPv6 filter added successfully
 * @retval false Both IPv4 and IPv6 filter additions failed
 *
 * @see ConfigureIPsecPolicy()
 * @see CleanupIPsec()
 * @note Filters are named with "(IPv4)" or "(IPv6)" suffixes
 * @note Gracefully continues if one IP version fails
 */
bool AddWFPFilter(IPsecContext* context, unsigned short port, bool isServer);

/** @} */ // end of ipsec group

#endif // IPSEC_WFP_H
