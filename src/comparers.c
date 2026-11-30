/*******************************************************************************
* MIT License
*
* Copyright (c) 2026 Curtis McCoy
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

#include "types.h"

#include "math.h"

int compare_float_vptr(const void* p_lhs, const void* p_rhs) {
  float lhs = *(const float*)p_lhs;
  float rhs = *(const float*)p_rhs;
  if (isnan(lhs)) return isnan(rhs) ? 0 : 1;
  if (isnan(rhs)) return -1;
  return (lhs > rhs) - (lhs < rhs);
}

int compare_double_vptr(const void* p_lhs, const void* p_rhs) {
  double lhs = *(const double*)p_lhs;
  double rhs = *(const double*)p_rhs;
  if (isnan(lhs)) return isnan(rhs) ? 0 : 1;
  if (isnan(rhs)) return -1;
  return (lhs > rhs) - (lhs < rhs);
}

int compare_int32_vptr(const void* p_lhs, const void* p_rhs) {
  float lhs = *(const int32_t*)p_lhs;
  float rhs = *(const int32_t*)p_rhs;
  return (lhs > rhs) - (lhs < rhs);
}

int compare_int64_vptr(const void* p_lhs, const void* p_rhs) {
  float lhs = *(const int64_t*)p_lhs;
  float rhs = *(const int64_t*)p_rhs;
  return (lhs > rhs) - (lhs < rhs);
}
