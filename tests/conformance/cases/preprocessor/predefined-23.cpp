/* cf-test
purpose = "The predefined language macro selects the C++23 specification."
clauses = ["cpp.predefined"]
mode = "constexpr"
years = [23]
*/
static_assert(__cplusplus == 202302L);
