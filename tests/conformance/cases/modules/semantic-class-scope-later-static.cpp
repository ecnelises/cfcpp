/* cf-test
purpose = "A static member function can name a later constant through the current template-id."
clauses = ["module.import", "except.spec"]
units = ["units/semantic_class_scope_later_static.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_later_static;
int main() { return noexcept(X<int>::f()) && !noexcept(X<char>::f()) ? 42 : 1; }
