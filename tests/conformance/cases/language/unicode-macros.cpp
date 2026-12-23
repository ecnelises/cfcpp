/* cf-test
purpose = "Advertise versioned character and literal features in each dialect."
clauses = ["cpp.predefined","lex.ccon"]
mode = "run"
result = 42
*/
static_assert(__cpp_unicode_literals==200710L);
static_assert(__cpp_unicode_characters==200704L);
static_assert(__cpp_raw_strings==200710L);
#if __cplusplus >= 202302L
static_assert(__cpp_char8_t==202207L);
static_assert(__cpp_named_character_escapes==202207L);
#else
static_assert(__cpp_char8_t==201811L);
#ifdef __cpp_named_character_escapes
#error named characters unavailable
#endif
#endif
int main(){return 42;}
