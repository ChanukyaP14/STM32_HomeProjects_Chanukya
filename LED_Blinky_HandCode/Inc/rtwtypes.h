/*===========================================================================*
 * Limits for integer types                                                  *
 *===========================================================================*/
#define MAX_int8_T                    ((int8_T)(127))
#define MIN_int8_T                    ((int8_T)(-128))
#define MAX_uint8_T                   ((uint8_T)(255U))
#define MAX_int16_T                   ((int16_T)(32767))
#define MIN_int16_T                   ((int16_T)(-32768))
#define MAX_uint16_T                  ((uint16_T)(65535U))
#define MAX_int32_T                   ((int32_T)(2147483647))
#define MIN_int32_T                   ((int32_T)(-2147483647-1))
#define MAX_uint32_T                  ((uint32_T)(0xFFFFFFFFU))
#define MAX_int64_T                   ((int64_T)(9223372036854775807LL))
#define MIN_int64_T                   ((int64_T)(-9223372036854775807LL-1LL))
#define MAX_uint64_T                  ((uint64_T)(0xFFFFFFFFFFFFFFFFULL))

/* Block D-Work pointer type */
typedef void * pointer_T;

#endif                                 /* RTWTYPES_H */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */