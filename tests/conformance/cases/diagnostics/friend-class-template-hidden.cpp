/* cf-test
purpose = "Instantiating the befriending class does not publish a friend-only class."
clauses = ["class.friend", "temp.friend", "basic.scope"]
mode = "diagnose"
code = "E.lookup.type"
*/
template<class T> struct Envelope { friend struct Reader; };
Envelope<int> first;
Reader *r; // cf-fail
