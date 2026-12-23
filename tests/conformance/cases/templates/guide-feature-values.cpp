/* cf-test
purpose = "Advertise the deduction guide and inherited constructor feature values."
clauses = ["over.match.class.deduct", "cpp.predefined"]
mode = "run"
result = 42
*/
static_assert(__cpp_inheriting_constructors == 201511L);
#if __cplusplus >= 202603L
static_assert(__cpp_deduction_guides == 202207L);
#else
static_assert(__cpp_deduction_guides == 201907L);
#endif
int main() { return 42; }
