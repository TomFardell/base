/*------*/
/* Text */
/*---------------------------------------------------------------------------------------------------------------*/
// This module contains a number of methods around strings. In particular, I am using a length-based approach for
// storing strings, rather than null-terminating them.
//
// Strings are immutable and cannot have their data altered after creation. In general, methods taking an arena
// will allocate their result on that arena. To print these strings, there is a method to convert back to a
// null-terminated C-style string.
//
// String builders are just linked lists containing a sequence of strings. This allows for more memory efficient
// construction of a string built from concatenating a lot of other strings. Doing this using concats would
// allocate the resulting string after each concatenation, so using a string builder should be preferred when the
// alternative would be numerous calls of concat/append.
/*---------------------------------------------------------------------------------------------------------------*/
#ifndef BASE_TEXT_H
#define BASE_TEXT_H

#include <stdarg.h>

#include "definitions.h"
#include "linked_list.h"
#include "memory.h"

typedef struct String {
  const char *str;
  U64 len;
} String;

define_array(String);
define_node(String);

#define Stringf ".*s"
#define stringf_args(s) (int)((s).len), (s).str

#define string_literal(cstr_lit) (String){(const char *)cstr_lit, (sizeof cstr_lit) - 1}

// Get a string given a memory location and length
String string_init(const char *str, U64 len);
// Get the string between a start location (inclusive) and an end location (exclusive)
String string_init_range(const char *start, const char *end);
// Get the string equivalent of a given cstring
String string_init_cstring(const char *cstr);
// Get the substring of a given string between a start index (inclusive) and an end index (exclusive)
String string_init_substring(String str, U64 start, U64 end);

// Get the null-terminated equivalent of a string for printing
char *string_get_cstring(Arena *a, String str);

// Check whether two strings are equal
bool string_equals(String s1, String s2);
// Check whether two strings are equal up to differences in case
bool string_like(String s1, String s2);

// Copy a string
String string_copy(Arena *a, String str);
// Get the result of prepending a given prefix to a string
String string_prepend(Arena *a, String str, String prefix);
// Get the result of appending a given suffix to a string
String string_append(Arena *a, String str, String suffix);
// Concatenate strings passed as variadic args
String string_concat(Arena *a, U64 count, ...);
// Concatenate an array of strings
String string_concat_arr(Arena *a, const StringArray str_arr);
// Join strings passed as variadic args with a given delimiter
String string_join(Arena *a, String delimiter, U64 count, ...);
// Join an array of strings with a given delimiter
String string_join_arr(Arena *a, String delimiter, const StringArray str_arr);
// Get the uppercase of a string
String string_upper(Arena *a, String str);
// Get the lowercase of a string
String string_lower(Arena *a, String str);
// Get the reverse of a string
String string_reverse(Arena *a, String str);
// Format a string using printf format rules
String string_format(Arena *a, const char *format, ...);
// Remove all instances of a substring from a string
String string_remove(Arena *a, String str, String rem);
// Replace all instances of a substring in a string with a new string
String string_replace(Arena *a, String str, String rem, String repl);

// Determine whether a substring exists in the given string
bool string_contains(String str, String substr);
// Get the index of the start of the first occurrence of a substring in a string
U64 string_find_first(String str, String substr);
// Get the indices of the start of all occurrence of a substring in a string
LinkNode *string_find_all(Arena *a, String str, String substr);

// Split a string into a linked list of tokens on a given delimiter, skipping empty tokens
LinkNode *string_split(Arena *a, String str, String delimiter);
// Split a string into a linked list of tokens on a given delimiter, allowing empty tokens
LinkNode *string_split_with_empty(Arena *a, String str, String delimiter);

// Add a string to the end of a string builder
void string_builder_add_string(Arena *a, LinkNode *sb_head, String str);
// Remove the last string from a string builder
String string_builder_pop(LinkNode *sb_head);
// Flatten a string builder into a single string
String string_builder_get_string(Arena *a, const LinkNode *sb_head);
// Flatten a string builder into a single cstring
char *string_builder_get_cstring(Arena *a, const LinkNode *sb_head);

#endif  // BASE_TEXT_H

// vim: filetype=c :
