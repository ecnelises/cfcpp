/* cf-test
purpose = "Repeated or narrowing-only alternatives disable the converting constructor"
clauses = ["variant.ctor","dcl.init.list"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
static_assert(!std::is_constructible_v<std::variant<int, int>, int>);
static_assert(!std::is_constructible_v<std::variant<float, short>, int>);
int main() { return 42; }
