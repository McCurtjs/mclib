/*******************************************************************************
* MIT License
*
* Copyright (c) 2024 Curtis McCoy
*
* Permission is hereby granted, free of charge, to any person obtaining a copy
* of this software and associated documentation files (the "Software"), to deal
* in the Software without restriction, including without limitation the rights
* to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
* copies of the Software, and to permit persons to whom the Software is
* furnished to do so, subject to the following conditions:
*
* The above copyright notice and this permission notice shall be included in all
* copies or substantial portions of the Software.
*
* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
* IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
* FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
* AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
* LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
* OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
* SOFTWARE.
*/

#ifndef MCLIB_SPAN_BYTE_
#define MCLIB_SPAN_BYTE_
#include "view_byte.h"
#define con_type byte
#define con_view_type view_byte_t
#include "span.h"
#undef con_type
#undef con_view_type
#endif

// Specialty span_byte_t functions

#ifdef MCLIB_SLICE_H_
# ifndef MCLIB_SPAN_BYTE_SLICE_FNS_
# define MCLIB_SPAN_BYTE_SLICE_FNS_

// \brief Converts a byte span to a string slice.
static inline slice_t span_byte_to_slice(span_byte_t span) {
  return view_to_slice(span.view.base);
}

// \brief Copies the contents of a slice into an array of bytes
slice_t slice_copy_to(slice_t str, span_byte_t dst, index_t* _pos);

# endif
#endif
