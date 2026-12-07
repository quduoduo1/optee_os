// SPDX-License-Identifier: BSD-2-Clause

#ifndef TC3_RSE_COMMS_H
#define TC3_RSE_COMMS_H

#include <stddef.h>
#include <stdint.h>
#include <tee_api_types.h>

TEE_Result tc3_rse_init(void);

TEE_Result tc3_rse_psa_call(uint32_t handle,
                           int16_t type,
                           const void *input,
                           size_t input_len,
                           void *output,
                           size_t *output_len,
                           int32_t *service_status);

#endif
