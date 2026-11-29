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

#ifndef MCLIB_STRING_H_
#define MCLIB_STRING_H_

#include "types.h"

#include "array_slice.h"

// \brief String is a handle type pointing to an immutable string on the heap.
//
// \brief Unlike slice_t, a String object has ownership of the data in its
//    contained range. Any String object returned from a function will have to
//    later be freed via str_delete(). Any slice returned from a function using
//    the String's range will have its lifecycle bound to the String, and will
//    be invalid once the String object is deleted.
typedef struct _opaque_String_base_t {
  union {
    const slice_t slice;
    struct {
      const char* const begin;
      union {
        const index_t length;
        const index_t size;
      };
    };
  };
}* String;

////////////////////////////////////////////////////////////////////////////////
// Constants
////////////////////////////////////////////////////////////////////////////////

// \brief String constant for an empty string
extern const String str_empty;

// \brief String constant for a "true" string
extern const String str_true;

// \brief String constant for a "false" string
extern const String str_false;

// \brief slice constant for a string representing whitespace characters
extern const String str_whitespace;

// \brief slice constant for a " " string
extern const String str_space;

// \brief slice constant for a newline character
extern const String str_newline;

// \brief slice constant for a tab character
extern const String str_tab;

////////////////////////////////////////////////////////////////////////////////
// Helper tools for type coalescing and variadic formgat arguments
////////////////////////////////////////////////////////////////////////////////

static inline slice_t _s2r_slice(slice_t slice, size_t _) {
  UNUSED(_);
  return slice;
}

static inline slice_t _s2r_str(String str, size_t _) {
  UNUSED(_);
  return str ? str->slice : slice_empty;
}

static inline slice_t _s2r_c_str(const char* str, size_t size) {
  if (size == sizeof(void*) || size == 0)
    return slice_from_c_str(str);
  return slice_build(str, (index_t)size - 1);
}

// Allow other headers to define "_s2r" as passthroughs, but replace them here
#ifdef _s2r
# undef _s2r
#endif

// \brief Macro to coalesce a String, slice, or char* into a slice.
#define _s2r(str) _Generic((str), \
  slice_t:      _s2r_slice,       \
  String:       _s2r_str,         \
  char*:        _s2r_c_str,       \
  const char*:  _s2r_c_str        \
)(str, sizeof(str))               //

typedef enum _str_argtype_t {
  _str_arg_end,
  _str_arg_ptr,
  _str_arg_slice,
  _str_arg_span,
  _str_arg_int,
  _str_arg_float,
  _str_arg_vec2,
  _str_arg_vec3,
  _str_arg_vec4,
  _str_arg_vec2i,
  _str_arg_vec3i
} _str_argtype_t;

typedef struct _str_arg_t {
  _str_argtype_t type;
  union {
    slice_t slice;
    view_slice_t view;
    ptrdiff_t i;
    double f;
    byte other[16];
  };
} _str_arg_t;

#include "str_format.h"

// \brief str_split and str_join argument macro
#define _spa(arg) _Generic((arg),       \
  slice_t:            _sarg_slice,      \
  String:             _sarg_str,        \
  slice_t*:           _sarg_slice_ptr,  \
  const slice_t*:     _sarg_slice_ptr,  \
  view_slice_t:       _sarg_view,       \
  span_slice_t:       _sarg_span,       \
  Array_slice:        _sarg_array,      \
  char*:              _sarg_c_str,      \
  const char*:        _sarg_c_str,      \
  int:                _sarg_int         \
)(arg)                                  //

////////////////////////////////////////////////////////////////////////////////
// Construction and basic type serialization
////////////////////////////////////////////////////////////////////////////////

#define str_copy(str)               istr_copy(_s2r(str))
String  str_build(const char* c_str, index_t length);
String  str_from_bool(bool b);
String  str_from_int(int i);
String  str_from_float(float f);

void    str_delete(String* str);

// \brief Returns the string if it's non-null and contains content, or the
//    fallback if the string is null, empty, or only contains spaces.
#define str_default(str, fallback)  slice_default(_s2r(str), _s2r(fallback))

// \brief Returns size of a string. Equivalent to str->size, but can also be
//    applied to slices and c-strings.
#define str_size(str)               slice_size(_s2r(str))

// \brief Returns true if the string is non-null and references a valid string
#define str_is_valid(str)           ((str) && slice_is_valid(_s2r(str)))

// \brief Gets a slice representing the input string, regardless of whether it's
//    an actual String, a slice_t, or a null-terminated C-style string.
#define slice_cast(str)             _s2r(str)

////////////////////////////////////////////////////////////////////////////////
// Parsing and basic type comparisons
////////////////////////////////////////////////////////////////////////////////

#define str_to_bool(str, out)       slice_to_bool(_s2r(str), out)
#define str_to_int(str, out)        slice_to_int(_s2r(str), out)
#define str_to_long(str, out)       slice_to_long(_s2r(str), out)
#define str_to_float(str, out)      slice_to_float(_s2r(str), out)
#define str_to_double(str, out)     slice_to_double(_s2r(str), out)

#define str_compare(lhs, rhs)       slice_compare(_s2r(lhs), _s2r(rhs))
#define str_compare_ci(lhs, rhs)    slice_compare_ci(_s2r(lhs), _s2r(rhs))
#define str_eq(lhs, rhs)            slice_eq(_s2r(lhs), _s2r(rhs))
#define str_eq_ci(lhs, rhs)         slice_eq_ci(_s2r(lhs), _s2r(rhs))
#define str_starts_with(str, start) slice_starts_with(_s2r(str), _s2r(start))
#define str_ends_with(str, end)     slice_ends_with(_s2r(str), _s2r(end))
#define str_contains(str, check)    slice_contains(_s2r(str), _s2r(check))
#define str_contains_char(s, chs)   slice_contains_char(_s2r(s), _s2r(chs))
#define str_contains_any(s, delims) slice_contains_any(_s2r(s), delims)
bool    str_is_null_or_empty(const String str);
#define str_count_str(str, delim)   slice_count_str(_s2r(str), _s2r(delim))
#define str_count_char(str, delims) slice_count_char(_s2r(str), _s2r(delims))
#define str_count_any(str, any)     slice_count_any(_s2r(str), any)

#define str_find(str, target, out)  slice_find_str(_s2r(str), _s2r(target))

#define str_find_last(st, t, out)   slice_find_last_str(_s2r(st), _s2r(t), out))
#define str_find_last_char(s, t, o) slice_find_last_char(_s2r(s), _s2r(t), o))
#define str_find_last_any(s, a, o)  slice_find_last_any(_s2r(s), a, o))

// \brief Gets the index of the next instance of the target string.
//
// \returns the index of the match, or str.size if it's not present.
#define str_index_of(str, target)   slice_index_of_str(_s2r(str), _s2r(target))

// \brief Gets the start of the next instance of the target string.
//
// \returns the index of the match, or str.size if it's not present.
#define str_index_of_char(str, tgt) slice_index_of_char(_s2r(str), tgt)

// \brief Gets the index of the next instance of any of the target strings.
//
// \returns the index of the match, or str.size if it's not present.
#define str_index_of_any(str, tgts) slice_index_of_any(_s2r(str), tgts)

// \brief Gets a token as a substring of str between the starting position `pos`
//    and the beginning of a delimiter matching the `delim` string.
//
// \returns a result object containing the token and delimiter. The value of
//    `pos` is updated to the start of the next token following the delimiter.
#define str_token(str, delim, pos)  slice_token_str(_s2r(str), _s2r(delim), pos)

// \brief Gets a token as a substring of str between the starting position `pos`
//    and any character matching one in the 'dels' string.
//
// \returns a result object containing the token and delimiter. The value of
//    `pos` is updated to the start of the next token following the delimiter.
#define str_token_char(s, dels, p)  slice_token_char(_s2r(s), _s2r(dels), p)

// \brief Gets a token as a substring of str between the starting position `pos`
//    and the beginning of any matching string in the 'any' span
//
// \returns a result object containing the token and delimiter. The value of
//    `pos` is updated to the start of the next token following the delimiter.
#define str_token_any(s, any, pos)  slice_token_any(_s2r(s), any, pos)

// \brief Gets a token as a substring of str between the starting position `pos`
//    and the next whitespace character. The delimiter in this case will include
//    all contiguous whitespace between the end of the found token and the start
//    of the next token, including spaces, tabs, and newlines.
//
// \returns a result object containing the token and delimiter. The value of
//    `pos` is updated to the start of the next token following the delimiter.
#define str_token_space(str, pos)   slice_token_space(_s2r(str), pos)

// \brief Gets a token as a substring of str between the starting position `pos`
//    and the next newline character.
//
// \brief When a file has mixed \r and \n line endings, \n is used and any
//    leading \r are included in the delimiter.
//
// \returns a result object containing the token and delimiter. The value of
//    `pos` is updated to the start of the next token following the delimiter.
#define str_token_line(str, pos)    slice_token_line(_s2r(str), pos)

////////////////////////////////////////////////////////////////////////////////
// Substrings
////////////////////////////////////////////////////////////////////////////////

// \brief Gets a substring as a slice within the input string or slice.
//
// \brief Works like javascript string.slice. Negative offsets for either the
//    start or end of the string represent an offset from the end of the string.
//
// \param str The string or slice to get a substring of. The returned
//    substring's lifetime will be dependent on the lifetime of str.
//
// \param start - The beginning of the subrange, inclusive.
//    - A non-negative value represents an offset from the beginning.
//    - A value less than zero represents an offset from the end.
//
// \param end - [optional] The end of the subrange, exclusive.
//    - A zero or positive value represents an offset from the beginning.
//    - A value less than one represents an offset from the end.
//
// \param __VA_ARGS__ - start, ?end
//
// \returns a slice as a substring of the input string.
#define str_substring(str, st, end) slice_substring(_s2r(str), st, end)

// \brief Alias for `str_substring`.
#define str_slice(str, st, end)     slice_substring(_s2r(str), st, end)

// \brief Drops `count` characters from the start (if positive) or end (if
//    negative) of the string.
#define str_drop(str, count)        slice_drop(_s2r(str), count)

// \brief Gets a substring of the first `count` characters of the start (if
//    positive) or end (if negative) from the string.
#define str_take(str, count)        slice_take(_s2r(str), count)

// \brief Returns the slice leading up to the first instance of the given
//    delimiter (includes the full string if the delimiter isn't found).
#define str_until(str, delim)       slice_until(_s2r(str), _s2r(delim))

// \brief Returns the slice following the first instance of the given
//    delimiter (returns the full string if the delimiter isn't found).
#define str_after(str, delim)       slice_after(_s2r(str), _s2r(delim))

// \brief Returns the slice leading up to the last instance of the given
//    delimiter (includes the full string if the delimiter isn't found).
#define str_until_last(str, delim)  slice_until_last(_s2r(str), _s2r(delim))

// \brief Returns the slice following the last instance of the given
//    delimiter (includes the full string if the delimiter isn't found).
#define str_after_last(str, delim)  slice_after_last(_s2r(str), _s2r(delim))

// \brief Returns the slice of S between the substring L and the first
//    occurrence of R that follows L. Takes from the front of the string if L
//    isn't found, and reads to the end if R isn't found.
#define str_between(S, L, R)        slice_between(_s2r(S), _s2r(L), _s2r(R))

// \brief Returns the slice of S between the substring L and the last
//    occurrence of string R. Takes from the front of the string if L
//    isn't found, and reads to the end if R isn't found.
#define str_between_outer(S, L, R)  slice_between_outer(_s2r(S),_s2r(L),_s2r(R))

// \brief Returns the slice of S between the last occurrence of L and the last
//    occurrence of R that follows L. Takes from the front of the string if L
//    isn't found, and reads to the end if R isn't found.
#define str_between_last(S, L, R)   slice_between_last(_s2r(S),_s2r(L),_s2r(R))

// \brief Returns a slice with leading and trailing whitespace omitted.
#define str_trim(str)               slice_trim(_s2r(str))

// \brief Returns a slice with leading whitespace omitted.
#define str_trim_start(str)         slice_trim_start(_s2r(str))

// \brief Returns a slice with trailing whitespace omitted.
#define str_trim_end(str)           slice_trim_end(_s2r(str))

////////////////////////////////////////////////////////////////////////////////
// Splits and joins
////////////////////////////////////////////////////////////////////////////////

// \brief Splits the string into an array of substrings based on the delimiter.
//
// \param str - The string to split into pieces.
//
// \param delims - delimiters to split the string against. Allowed params are
//    string types (String, slice_t, char*) or single chars ('x'). The
//    delimiters themselves are not included in the output.
//
// \returns an array of slices whose lifetimes are bound to str.
//    The Array must be deleted by the user via arr_str_delete(&arr).
#define str_split(str, ...) istr_split(_s2r(str),   \
  (_str_arg_t[]) { _va_exp(_spa, __VA_ARGS__) },    \
  _va_count(__VA_ARGS__)                            \
)                                                   //

#define str_split_at(str, index)    slice_split_at(_s2r(str), index)
#define str_split_str(str, delim)   slice_split_str(_s2r(str), _s2r(delim))
#define str_split_char(str, delims) slice_split_char(_s2r(str), _s2r(delims))
#define str_split_any(str, delims)  slice_split_any(_s2r(str), delims)

#define str_split_whitespace(str)   slice_split_whitespace(_s2r(str))

// \brief Splits the string into an array of substrings based on the delimiter.
//
// \param str - The string to tokenize.
//
// \param delims - delimiters to tokenize the string with. Can be string types
//    (String, slice_t, char*), single chars ('x'), or string spans/Arrays.
//
// \returns an array of slices in the string, including the delimiters.
#define str_tokenize(str, ...)                      \
  istr_tokenize(_s2r(str),                          \
    (_str_arg_t[]) { _va_exp(_spa, __VA_ARGS__) },  \
    _va_count(__VA_ARGS__)                          \
  )                                                 //

#define str_tokenize_str(s, delim)  slice_tokenize_str(_s2r(s), _s2r(delim))
#define str_tokenize_char(s, dels)  slice_tokenize_char(_s2r(s), _s2r(dels))
#define str_tokenize_any(s, dels)   slice_tokenize_any(_s2r(s), dels)

// \brief Splits the string into two parts around the first matching delimiter.
//
// \param str - The string to partition.
//
// \param delims - delimiters to search for. Can be string types (String, char*,
//    slice_t), single chars ('x'), or slice containers (Array_slice,
//    span_slice_t, view_slice_t).
//
// \returns a result type containing the left/right pair and found delimiter.
#define str_partition(str, ...)                     \
  istr_partition(_s2r(str),                         \
    (_str_arg_t[]) { _va_exp(_spa, __VA_ARGS__) },  \
    _va_count(__VA_ARGS__)                          \
  )                                                 //

#define str_partition_str(s, del)   slice_partition_str(_s2r(s), _s2r(del))
#define str_partition_char(s, dels) slice_partition_char(_s2r(s), _s2r(dels))
#define str_partition_any(s, any)   slice_partition_any(_s2r(s), _s2r(any))

// \brief Joins the provided strings, characters, and slices into one string.
//
// \param args - variadic set of strings, slices, chars, and slice spans.
//
// \returns a new string, which must be deleted later by the caller.
#define str_concat(...) istr_concat(                \
  (_str_arg_t[]) { _va_exp(_spa, __VA_ARGS__) },    \
  _va_count(__VA_ARGS__)                            \
)                                                   //

// \brief Joins an array of string slices into a new string, each separated by a
//    given delimiter.
//
// \param del - the delimiter to insert between each string in the array.
//   ex: (" + ", ["A", "B"]) will result in "A + B"
//
// \param args - variadic set of strings, slices, chars, and slice spans.
//
// \returns a new string, which must be deleted later by the caller.
#define str_join(del, ...) istr_join(_s2r(del),     \
  (_str_arg_t[]) { _va_exp(_spa, __VA_ARGS__) },    \
  _va_count(__VA_ARGS__)                            \
)                                                   //

#define str_replace(str, tok, w)    istr_replace(_s2r(str), _s2r(tok), _s2r(w))
#define str_replace_all(s, t, w)    istr_replace_all(_s2r(s), _s2r(t), _s2r(w))
#define str_prepend(str, length, c) istr_prepend(_s2r(str), length, c)
#define str_append(str, length, c)  istr_append(_s2r(str), length, c)

////////////////////////////////////////////////////////////////////////////////
// Output
////////////////////////////////////////////////////////////////////////////////

#define str_write(str)              slice_write(_s2r(str))

// \brief `String str_format(fmt, ...)`
// \brief Builds a new string from a format string and variable arguments.
//
// \brief The first parameter is always the format string, which takes argument
//    specifiers in the form {}, or with optional specifiers (denoted 
//    by brackets):
// 
//    {[index][![i|x|X|c]][:[+][<|^|>|=][#pad_char][width][.precision[+]]]}
//
//    - argument index:     {0}, {1}, ...
//    - type annotation:    {!x}, with index: {1!x}, with width {1!x:5}
//        - i, f: default
//        - x: hex
//        - X: HEX
//        - c: character
//        - b: binary
//        - o: octal (TODO)
//        - m: month, M: Month (TODO)
//        - d: day, D: Day (TODO)
//    - minimum width:      {:5}, with index: {1:5}
//    - alignment:          left {:<5}, right {:>5}, center {:^5}, ledger {:=5}
//        - < left align
//        - > right align
//        - ^ center align
//        - , comma-separated triplets (TODO)
//        - = ledger style (right-align, +/- signs left aligned)
//        - 0 ledger with leading zeroes {:05}, equivalent to {:#0=5}
//    - padding character:  {:#,5} fills whitespace with ',' instead of ' '
//    - sign for positives: {:+}, with index and width: {1:+5}
//    - precision (floats): {:.3}, use trailing zeroes on precision {:5.3+}
//    - exponent (TODO):    {:.3e}, {:.3E} (should be {!e}?)
//
// \returns a new string, which must be deleted later by the caller.
#define str_format(fmt, ...) istr_format(_s2r(fmt), \
  (_str_arg_t[]) { _va_exp(_sfa, __VA_ARGS__) },    \
  _va_count(__VA_ARGS__)                            \
)                                                   //

// \brief `void str_print(fmt, ...)`
// \brief Prints a formatted string as a log.
// \brief See str_format for details on formatting.
#define str_print(fmt, ...) istr_print(_s2r(fmt),   \
  (_str_arg_t[]) { _va_exp(_sfa, __VA_ARGS__) },    \
  _va_count(__VA_ARGS__)                            \
)                                                   //

// \brief `void str_log(fmt, ...)`
// \brief Prints a formatted string as a log. Differes from str_print in that
//    values are not printed in release mode (TODO).
// \brief See str_format for details on formatting.
#define str_log(fmt, ...) istr_log(_s2r(fmt),       \
  (_str_arg_t[]) { _va_exp(_sfa, __VA_ARGS__) },    \
  _va_count(__VA_ARGS__)                            \
)                                                   //

//String str_pad_left(slice_t str, index_t length, char c);
//String str_pad_right(slice_t str, index_t length, char c);

String      istr_copy(slice_t str);
String      istr_concat(_str_arg_t args[], index_t count);
String      istr_join(slice_t delim, _str_arg_t args[], index_t count);
String      istr_prepend(slice_t str, index_t length, char c);
String      istr_append(slice_t str, index_t length, char c);
String      istr_format(slice_t fmt, _str_arg_t args[], index_t count);
//String    istr_to_upper(slice_t str);
//String    istr_to_lower(slice_t str);

Array_slice istr_split(slice_t str, _str_arg_t args[], index_t count);
Array_slice istr_tokenize(slice_t st, _str_arg_t args[], index_t count);

//Array     istr_match(slice_t str, slice_t regex);
//Array     istr_parenthetize(slice_t str); // block out segments by parens? ([{}])
// for replace, start with basic string replace, maybe later look into adding regex support?
//    differentiate between regular strings and regex with the regular "a" vs "/a/"
//String    istr_replace(slice_t str, slice_t to_rep, slice_t with);
//String    istr_replace_all(slice_t str, slice_t r, slice_t w);
void        istr_print(slice_t fmt, _str_arg_t args[], index_t count);
void        istr_log(slice_t fmt, _str_arg_t args[], index_t count);

////////////////////////////////////////////////////////////////////////////////
// Additional functions brought in when other headers are present
////////////////////////////////////////////////////////////////////////////////

#ifdef MCLIB_ARRAY_BYTE_
# include "array_byte.h"
#endif

#endif
