/* cf-test
purpose = "A move-only value cannot be supplied to the converting constructor"
clauses = ["any.cons"]
mode = "constexpr"
*/
#include <any>
#include <memory>
static_assert(!std::is_constructible_v<std::any, std::unique_ptr<int>>);
