// cgsb.h

#ifndef cgsb_H
#define cgsb_H

#include <stddef.h>
#define CGDA_IMPLEMENTATION
#include "cg_da.h"


typedef struct{
    cgda buf;
}cgsb;

cgsb cgsb_init(int capacity);

// Adds information to the
// end of the current sequence
void cgsb_append(cgsb *builder, void *info);

// Inserts a string at a specified index
void cgsb_insert(cgsb *builder, int idx, void *info);

// Removes characters within a specified range.
// Can use this method to remove only one char by
// specifying the same start and end index.
void cgsb_remove(cgsb *builder, int start, int end);


void cgsb_replace(cgsb *builder, void *str1, void *str2);
#ifdef CGSB_IMPLEMENTATION


// -------------------------------------------

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

cgsb cgsb_init(int capacity){
    cgsb sb;
    sb.buf = cgda_init(capacity, sizeof(char));
    return sb;
}

void cgsb_append(cgsb *builder, void *info){
    if (builder->buf.length > 0){
        builder->buf.length--;
    }
    int len = strlen(info);
    for (int i = 0; i < len; i++){
        cgda_push(&builder->buf, &info[i]);
    }
    char null = '\0';
    cgda_push(&builder->buf, &null);
}

void cgsb_insert(cgsb *builder, int idx, void *info){
    int len = strlen(info);
    for (int i = 0; i < len; i++){
        cgda_insert(&builder->buf, idx + i, &info[i]);
    }
}

void cgsb_remove(cgsb *builder, int start, int end){
    for (int j = start; j <= end; j++){
        cgda_remove(&builder->buf, start);
    }
}


void cgsb_replace(cgsb *builder, void *str1, void *str2){
    // check if str1 is in builder
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    for (int i = 0; i <= builder->buf.length - len1; i++){
        if (memcmp((char *)builder->buf.data + i, str1, strlen(str1)) == 0){
            // found at idx i replace str1 in builder with str2
            if (len2 > len1){
                // make room before writing
                int remainder = len2 - len1;
                //printf("length: %d, i: %d, len1: %d, len2: %d, remainder: %d\n",
                //    builder->buf.length, i, len1, len2, remainder);
                memmove(
                       (char *)builder->buf.data + i + len2,
                       (char *)builder->buf.data + i + len1,
                       builder->buf.length - i - len1 + 1);
                builder->buf.length += remainder;
            }
            else if (len2 < len1){
                // close gap aftter writing
                cgsb_remove(builder, i + strlen(str2), i + strlen(str1) - 1);
            }
            memcpy((char *)builder->buf.data + i, str2, strlen(str2));
        }
    }
}

#endif // CGSB_IMPLEMENTATION
#endif // CGSB_H
