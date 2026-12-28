/* cf-test
purpose = "Evaluate each logical fold constraint in the importing dialect and stop substitution at the decisive element."
clauses = ["module.interface", "temp.constr.atomic", "temp.constr.normal", "temp.variadic"]
mode = "run"
result = 42
units = ["units/semantic_fold_satisfaction.cppm"]
[cxx26]
clauses = ["module.interface", "temp.constr.atomic", "temp.constr.normal", "temp.variadic", "temp.constr.fold"]
*/
import semantic_fold_satisfaction;

struct Yes { static constexpr bool ok = true, check = true; };
struct No { static constexpr bool ok = false; };
struct Missing {};
struct NonBool { static constexpr int ok = 1; };

constexpr bool per_element = __cplusplus > 202302L;
static_assert(All<> && !Any<> && Init<> && Tail<>);
static_assert(Any<Yes, Missing> == per_element);
static_assert(Any<Missing, Yes> == per_element);
static_assert(Init<Missing> == per_element);
static_assert(Tail<Missing> == per_element);
static_assert(SomeBoth<No, Yes, Missing> == per_element);
static_assert(!All<Missing, Yes> && !Any<Missing, No>);
static_assert(Any<Yes, NonBool> && !All<No, NonBool>);
int main() { return 42; }
