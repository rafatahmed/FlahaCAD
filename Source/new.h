// Compatibility shim for MFC headers that still include the removed MSVC
// legacy header <new.h>. MSVC 2022 provides the equivalent standard header.
#pragma once

#include <new>

// Prevent afx.h from attempting to include this legacy header a second time.
#ifndef _INC_NEW
#define _INC_NEW
#endif
