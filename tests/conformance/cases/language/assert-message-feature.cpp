/* cf-test
purpose = "Advertise the static assertion wording for each standard mode."
clauses = ["dcl.pre", "cpp.predefined"]
mode = "run"
result = 42
*/
#if __cplusplus >= 202400L
static_assert(__cpp_static_assert == 202306L);
#else
static_assert(__cpp_static_assert == 201411L);
#endif
int main() { return 42; }
