// SPDX-License-Identifier: BSD-2-Clause

#ifndef TC3_MHU_COMPAT_H
#define TC3_MHU_COMPAT_H

#include <compiler.h>
#include <stdint.h>
#include <util.h>

#ifndef U
#define U(x) x##U
#endif

#ifndef __maybe_unused
#define __maybe_unused __attribute__((unused))
#endif

#endif
