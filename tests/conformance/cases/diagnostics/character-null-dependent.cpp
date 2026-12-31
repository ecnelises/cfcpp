/* cf-test
purpose = "Conversion after substitution preserves the character token category."
clauses = ["lex.ccon", "conv.ptr", "temp.inst"]
mode = "diagnose"
code = "E.type.conversion"
*/
template<class T> T zero() {
  return u'\0'; // cf-fail
}
int main() { return zero<int*>() != nullptr; }
