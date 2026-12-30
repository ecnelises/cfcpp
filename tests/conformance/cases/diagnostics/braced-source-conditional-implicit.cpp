/* cf-test
purpose = "Keep the copy and move candidates when the conditional specifier is false."
clauses = ["over.match.list", "class.conv.ctor"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct Count {
  Count(int);
};
template<bool direct> struct Amount {
  explicit(direct) Amount(Count);
};
Amount<false> value({42}); // cf-fail
