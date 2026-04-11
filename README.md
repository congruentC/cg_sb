# cg_sb
 
A growable string buffer for C. You append to it and read the result when you are done, without managing memory manually at each step.
 
Part of [CongruentC](https://github.com/CongruentC).
 
---
 
## Dependencies
 
`cg_sb` is built on top of `cg_da`. You need `cg_da.h` present in your project alongside `cg_sb.h`. You could also put `cg_da.h` in a separate folder like how standard header files or stored.
 
---
 
## Usage
In exactly one translation unit, define both implementation macros before including:
 
```c
#define CGDA_IMPLEMENTATION
#define CGSB_IMPLEMENTATION
#include "cg_sb.h"
```
 
Every other file includes it bare:
 
```c
#include "cg_sb.h"
```
 
---
 
## Example
 
```c
#define CGDA_IMPLEMENTATION
#define CGSB_IMPLEMENTATION
#include "cgsb.h"
#include <stdio.h>
 
int main(void) {
    cgsb sb = cgsb_init(64);
 
    cgsb_append(&sb, "Hello");
    cgsb_append(&sb, ", ");
    cgsb_append(&sb, "world");
    cgsb_replace(&sb, "world", "C");
 
    printf("%s\n", (char *)sb.buf.data);
    return 0;
}
```
 
Output:
```
Hello, C
```
 
---
 
## API
 
### Construction
 
```c
cgsb cgsb_init(int capacity);
```
Initializes a string builder with the given initial capacity. The buffer grows automatically as needed.
 
---
 
### Appending
 
```c
void cgsb_append(cgsb *builder, void *info);
```
Appends a null-terminated string to the end of the buffer. The builder maintains a null terminator internally so the buffer is always a valid C string.
 
---
 
### Inserting
 
```c
void cgsb_insert(cgsb *builder, int idx, void *info);
```
Inserts a null-terminated string at the given index, shifting everything after it to the right.
 
---
 
### Removing
 
```c
void cgsb_remove(cgsb *builder, int start, int end);
```
Removes all characters from index `start` to `end`, inclusive. To remove a single character, pass the same value for both.
 
---
 
### Replacing
 
```c
void cgsb_replace(cgsb *builder, void *str1, void *str2);
```
Replaces all occurrences of `str1` in the buffer with `str2`. The lengths of `str1` and `str2` do not need to match.
 
---
 
## Reading the result
 
The buffer is always null-terminated internally. To use it as a C string:
 
```c
char *result = (char *)sb.buf.data;
```
 
---
 
## License
 
MIT
