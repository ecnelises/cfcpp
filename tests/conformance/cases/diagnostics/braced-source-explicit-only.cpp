/* cf-test
purpose = "Reject an explicit copy source selected with a default argument."
clauses = ["over.match.list", "over.match.ctor"]
mode = "diagnose"
code = "E.init.explicit"
*/
template<bool direct> struct Pair {
  explicit(direct) Pair(int, int, int = 0);
};
Pair<true> item({6, 7}); // cf-fail
