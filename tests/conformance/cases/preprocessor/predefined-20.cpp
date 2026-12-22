/* cf-test
purpose = "The predefined language macro selects the C++20 specification."
clauses = ["cpp.predefined"]
mode = "constexpr"
years = [20]
*/
static_assert(__cplusplus == 202002L);
