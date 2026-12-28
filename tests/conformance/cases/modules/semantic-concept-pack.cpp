/* cf-test
purpose = "Preserve C++26 concept template packs, forwarding and the direction of unary and binary folds when ordering imported overloads."
clauses = ["module.interface", "temp.arg.template", "temp.constr.normal", "temp.constr.order", "temp.constr.fold", "temp.variadic"]
mode = "run"
years = [26]
result = 42
units = ["units/semantic_concept_pack.cppm"]
*/
import semantic_concept_pack;

template<class T> concept Byte = sizeof(T) == 1;
static_assert(All<int> && Forward<void> && !Any<int>);
static_assert(Forward<char, Byte, Sized> && !Forward<int, Sized, Byte>);
static_assert(Any<char, Four, Byte> && !Any<double, Four, Byte>);
static_assert(a(0) == 14 && b(0) == 14 && c(0) == 14);
int main() { return a(0) + b(0) + c(0); }
