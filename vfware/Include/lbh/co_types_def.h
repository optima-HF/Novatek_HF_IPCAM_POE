#ifndef _CO_TYPES_DEF_H_
#define _CO_TYPES_DEF_H_

/****************************************************************************
 *
 * Common definitions
 *
 ****************************************************************************/

#ifdef FALSE
#undef FALSE
#endif
#ifdef TRUE
#undef TRUE
#endif

typedef enum { FALSE = 0, TRUE = 1 } Boolean;

//#ifndef BOOL
//typedef unsigned char               BOOL;
//#endif
#ifndef U8
typedef unsigned char               U8;
#endif
#ifndef U16
typedef unsigned short              U16;
#endif
#ifndef U32
typedef unsigned int                U32;
#endif
#ifndef S8
typedef signed char                 S8;
#endif
#ifndef S16
typedef signed short                S16;
#endif
#ifndef S32
typedef signed int                  S32;
#endif
#ifndef u8
typedef unsigned char               u8;
#endif
#ifndef u16
typedef unsigned short              u16;
#endif
#ifndef u32
typedef unsigned long               u32;
#endif
#ifndef u64
typedef unsigned long long          u64;
#endif
#ifndef s8
typedef signed char                 s8;
#endif
#ifndef s16
typedef signed short                s16;
#endif
#ifndef s32
typedef signed long                 s32;
#endif
#ifndef s64
typedef signed long long            s64;
#endif
#ifndef byte
typedef unsigned char               byte;           /*  unsigned 8-bit data     */
#endif
#ifndef word
typedef unsigned short              word;           /*  unsigned 16-bit data    */
#endif
#ifndef dword
typedef unsigned long               dword;          /*  unsigned 32-bit data    */
#endif


#endif /* _CO_TYPES_DEF_H_ */
