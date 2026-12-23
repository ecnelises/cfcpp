/* cf-test
purpose = "A scalar prvalue cannot be cast to a reference with const_cast."
clauses = ["expr.const.cast"]
mode = "diagnose"
code = "E.cast.const"
*/
auto &&v = const_cast<const int &&>(42); // cf-fail
