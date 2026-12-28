/* cf-test
purpose = "Apply a consumer template to a provider class or alias template as an explicit nested argument."
clauses = ["module.interface", "temp.arg.template", "temp.alias", "temp.param"]
mode = "run"
result = 42
units = ["units/semantic_template_head_name.cppm"]
*/
import semantic_template_head_name;

template<template<class> class P, class T> struct Holder { P<T> data; };
int main() {
  Named<Holder, int> a{{20}};
  Pair<Holder, int> b{{10, 12}};
  return a.data.item + b.data[0] + b.data[1];
}
