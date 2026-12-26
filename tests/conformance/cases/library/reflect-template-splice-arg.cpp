/* cf-test
purpose = "Recognize template [:r:]<...> as a template opener in template arguments."
clauses = ["temp.names", "basic.splice"]
mode = "run"
result = 0
years = [26]
*/
#include <meta>
#include <type_traits>

template <class T> struct Box {
  using elem = T;
};

template <class T> struct Outer {
  using elem = typename T::elem;
};

template <class T> constexpr T twice(T x) { return x + x; }

constexpr int k = 5;

static_assert(std::is_same_v<template [:^^Box:]<int>, Box<int>>);
static_assert(std::is_same_v<template [:^^Box:]<int>::elem, int>);
static_assert(std::is_same<template [:^^Box:]<double>::elem, double>::value);
static_assert(
    std::is_same_v<template [:^^Outer:]<template [:^^Box:]<int>>::elem, int>);
static_assert(std::bool_constant<[:^^k:] < 10>::value);
static_assert(!std::bool_constant<[:^^k:] < 3>::value);
static_assert(std::bool_constant<template [:^^twice:]<int>(21) == 42>::value);

int main() {
  return (template [:^^twice:]<int>(21) == 42 && [:^^k:] == 5) ? 0 : 1;
}
