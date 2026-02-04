#include "flag.hh"

/*
 *
 *  Code was generated thanks to tigress (see tigress.wtf) from the following
 * command:
 *
 *  /opt/tigress/3.1/tigress --Environment=x86_64:Linux:Gcc:4.6 \
 *    --Transform=EncodeLiterals --EncodeLiteralsEncoderName=string_encoder
 * --Functions=get_flag \
 *    --Transform=Virtualize --VirtualizeDispatch=direct
 * --Functions=string_encoder \ main.c --out=result.c
 *
 *  From the following function:
 *
 *  ```c
 *  void get_flag(char *buffer) {
 *    char *flag = "JDHACK{yOU_fOunD_ThE_$eCR3t_R0om}";
 *    char *flagptr = flag;
 *    char *bufferptr = buffer;
 *    while (*flagptr) {
 *      *bufferptr = *flagptr;
 *      ++flagptr;
 *      ++bufferptr;
 *    }
 *    *bufferptr = 0;
 *  }
 *  ```
 *
 */

static char encodeStrings_litStr0[34];

union _2_string_encoder_$node {
  char _char;
  unsigned int _unsigned_int;
  unsigned char _unsigned_char;
  long _long;
  unsigned long _unsigned_long;
  void *_void_star;
  unsigned short _unsigned_short;
  unsigned long long _unsigned_long_long;
  signed char _signed_char;
  long long _long_long;
  int _int;
  short _short;
};

void string_encoder(int n, char str[]) {
  char _2_string_encoder_$locals[8];
  union _2_string_encoder_$node _2_string_encoder_$stack[1][32];
  union _2_string_encoder_$node *_2_string_encoder_$sp[1];
  void **_2_string_encoder_$pc[1];
  void *_2_string_encoder_$array[1][870] =
      {{&&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__goto$label_LAB_0,
        (void *)1UL,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__switch$expr_STA_0$max_LIT_0$min_LIT_1$default_LAB_2$jumpTab_LABLST_3,
        (void *)0UL,
        (void *)0UL,
        (void *)858UL,
        (void *)4UL,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)74UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)68UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)72UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)65UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)67UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)75UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)123UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)121UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)79UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)85UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)95UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)102UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)79UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)117UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)110UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)68UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)95UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)84UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)104UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)69UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)95UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)36UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)101UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)67UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)82UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)51UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)116UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)95UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)82UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)48UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)111UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)109UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)125UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0,
        &&_2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_void_star$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1,
        &&_2_string_encoder__formal$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)0UL,
        &&_2_string_encoder__store_char$right_STA_0$left_STA_1,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__constant_int$result_STA_0$value_LIT_0,
        (void *)1UL,
        &&_2_string_encoder__local$result_STA_0$value_LIT_0,
        (void *)4UL,
        &&_2_string_encoder__load_int$left_STA_0$result_STA_0,
        &&_2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1,
        &&_2_string_encoder__store_int$right_STA_0$left_STA_1,
        &&_2_string_encoder__goto$label_LAB_0,
        (void *)1UL,
        &&_2_string_encoder__goto$label_LAB_0,
        (void *)1UL,
        &&_2_string_encoder__returnVoid$}};
  int control11;
  int min12;
  int max13;
  int default14;
  void **jumpTab15;

  {
    _2_string_encoder_$sp[0] = _2_string_encoder_$stack[0];
    _2_string_encoder_$pc[0] = _2_string_encoder_$array[0];
    goto *(*(_2_string_encoder_$pc[0]));
  Lab_2000001: /* CIL Label */;
  _2_string_encoder__formal$result_STA_0$value_LIT_0: /* CIL Label */;
    (_2_string_encoder_$pc[0])++;
    switch (*((int *)_2_string_encoder_$pc[0])) {
      case 1:
        (_2_string_encoder_$sp[0] + 1)->_void_star = (void *)(str);
        break;
      case 0:
        (_2_string_encoder_$sp[0] + 1)->_void_star = (void *)(&n);
        break;
    }
    (_2_string_encoder_$sp[0])++;
    (_2_string_encoder_$pc[0])++;
    goto *(*(_2_string_encoder_$pc[0]));
  _2_string_encoder__switch$expr_STA_0$max_LIT_0$min_LIT_1$default_LAB_2$jumpTab_LABLST_3: /* CIL Label */
      ;
    (_2_string_encoder_$pc[0])++;
    control11 = (_2_string_encoder_$sp[0] + 0)->_int;
    (_2_string_encoder_$sp[0])--;
    min12 = *((int *)(_2_string_encoder_$pc[0] + 1));
    max13 = *((int *)_2_string_encoder_$pc[0]);
    default14 = *((int *)(_2_string_encoder_$pc[0] + 2));
    jumpTab15 = (void **)(_2_string_encoder_$pc[0] + 3);
    if (control11 < min12) {
      _2_string_encoder_$pc[0] += default14;
    } else if (control11 > max13) {
      _2_string_encoder_$pc[0] += default14;
    } else {
      _2_string_encoder_$pc[0] +=
          *((int *)((char *)jumpTab15 + (control11 - min12) * 8));
    }
    goto *(*(_2_string_encoder_$pc[0]));
  _2_string_encoder__Mult_unsigned_long_unsigned_long2unsigned_long$left_STA_0$result_STA_0$right_STA_1: /* CIL Label */
      ;
    (_2_string_encoder_$pc[0])++;
    (_2_string_encoder_$sp[0] + -1)->_unsigned_long =
        (_2_string_encoder_$sp[0] + 0)->_unsigned_long *
        (_2_string_encoder_$sp[0] + -1)->_unsigned_long;
    (_2_string_encoder_$sp[0])--;
    goto *(*(_2_string_encoder_$pc[0]));
  _2_string_encoder__convert_int2unsigned_long$left_STA_0$result_STA_0: /* CIL
                                                                           Label
                                                                         */
      ;
    (_2_string_encoder_$pc[0])++;
    (_2_string_encoder_$sp[0] + 0)->_unsigned_long =
        (unsigned long)(_2_string_encoder_$sp[0] + 0)->_int;
    goto *(*(_2_string_encoder_$pc[0]));
  _2_string_encoder__PlusA_int_int2int$left_STA_0$result_STA_0$right_STA_1: /* CIL
                                                                               Label */
      ;
    (_2_string_encoder_$pc[0])++;
    (_2_string_encoder_$sp[0] + -1)->_int =
        (_2_string_encoder_$sp[0] + 0)->_int +
        (_2_string_encoder_$sp[0] + -1)->_int;
    (_2_string_encoder_$sp[0])--;
    goto *(*(_2_string_encoder_$pc[0]));
  _2_string_encoder__goto$label_LAB_0: /* CIL Label */;
    (_2_string_encoder_$pc[0])++;
    _2_string_encoder_$pc[0] += *((int *)_2_string_encoder_$pc[0]);
    goto *(*(_2_string_encoder_$pc[0]));
  _2_string_encoder__store_int$right_STA_0$left_STA_1: /* CIL Label */;
    (_2_string_encoder_$pc[0])++;
    *((int *)(_2_string_encoder_$sp[0] + -1)->_void_star) =
        (_2_string_encoder_$sp[0] + 0)->_int;
    _2_string_encoder_$sp[0] += -2;
    goto *(*(_2_string_encoder_$pc[0]));
  _2_string_encoder__constant_void_star$result_STA_0$value_LIT_0: /* CIL Label
                                                                   */
      ;
    (_2_string_encoder_$pc[0])++;
    (_2_string_encoder_$sp[0] + 1)->_void_star = *(_2_string_encoder_$pc[0]);
    (_2_string_encoder_$sp[0])++;
    (_2_string_encoder_$pc[0])++;
    goto *(*(_2_string_encoder_$pc[0]));
  _2_string_encoder__returnVoid$: /* CIL Label */;
    (_2_string_encoder_$pc[0])++;
    return;
    goto *(*(_2_string_encoder_$pc[0]));
  _2_string_encoder__local$result_STA_0$value_LIT_0: /* CIL Label */;
    (_2_string_encoder_$pc[0])++;
    (_2_string_encoder_$sp[0] + 1)->_void_star =
        (void *)(_2_string_encoder_$locals +
                 *((int *)_2_string_encoder_$pc[0]));
    (_2_string_encoder_$sp[0])++;
    (_2_string_encoder_$pc[0])++;
    goto *(*(_2_string_encoder_$pc[0]));
  _2_string_encoder__PlusPI_void_star_int2void_star$left_STA_0$result_STA_0$right_STA_1: /* CIL Label */
      ;
    (_2_string_encoder_$pc[0])++;
    (_2_string_encoder_$sp[0] + -1)->_void_star =
        (_2_string_encoder_$sp[0] + 0)->_void_star +
        (_2_string_encoder_$sp[0] + -1)->_int;
    (_2_string_encoder_$sp[0])--;
    goto *(*(_2_string_encoder_$pc[0]));
  _2_string_encoder__store_char$right_STA_0$left_STA_1: /* CIL Label */;
    (_2_string_encoder_$pc[0])++;
    *((char *)(_2_string_encoder_$sp[0] + -1)->_void_star) =
        (_2_string_encoder_$sp[0] + 0)->_char;
    _2_string_encoder_$sp[0] += -2;
    goto *(*(_2_string_encoder_$pc[0]));
  _2_string_encoder__constant_unsigned_long$result_STA_0$value_LIT_0: /* CIL
                                                                         Label
                                                                       */
      ;
    (_2_string_encoder_$pc[0])++;
    (_2_string_encoder_$sp[0] + 1)->_unsigned_long =
        *((unsigned long *)_2_string_encoder_$pc[0]);
    (_2_string_encoder_$sp[0])++;
    (_2_string_encoder_$pc[0])++;
    goto *(*(_2_string_encoder_$pc[0]));
  _2_string_encoder__PlusPI_void_star_unsigned_long2void_star$right_STA_0$result_STA_0$left_STA_1: /* CIL Label */
      ;
    (_2_string_encoder_$pc[0])++;
    (_2_string_encoder_$sp[0] + -1)->_void_star =
        (_2_string_encoder_$sp[0] + -1)->_void_star +
        (_2_string_encoder_$sp[0] + 0)->_unsigned_long;
    (_2_string_encoder_$sp[0])--;
    goto *(*(_2_string_encoder_$pc[0]));
  _2_string_encoder__constant_int$result_STA_0$value_LIT_0: /* CIL Label */;
    (_2_string_encoder_$pc[0])++;
    (_2_string_encoder_$sp[0] + 1)->_int = *((int *)_2_string_encoder_$pc[0]);
    (_2_string_encoder_$sp[0])++;
    (_2_string_encoder_$pc[0])++;
    goto *(*(_2_string_encoder_$pc[0]));
  _2_string_encoder__load_int$left_STA_0$result_STA_0: /* CIL Label */;
    (_2_string_encoder_$pc[0])++;
    (_2_string_encoder_$sp[0] + 0)->_int =
        *((int *)(_2_string_encoder_$sp[0] + 0)->_void_star);
    goto *(*(_2_string_encoder_$pc[0]));
  }
}

void get_flag(char *buffer) {
  char *flag;
  char *flagptr;
  char *bufferptr;

  {
    string_encoder(0, encodeStrings_litStr0);
    flag = (char *)(encodeStrings_litStr0);
    flagptr = flag;
    bufferptr = buffer;
    while (*flagptr) {
      *bufferptr = *flagptr;
      flagptr++;
      bufferptr++;
    }
    *bufferptr = (char)0;
    return;
  }
}
