/* cf-test
purpose = "The type of a constant template argument does not contribute associated entities."
clauses = ["basic.lookup.argdep"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace data { enum class Tag { n }; }
template<data::Tag T> struct Box {};
namespace data { int read(Box<Tag::n>){return 42;} }
int main(){return read(Box<data::Tag::n>{});} // cf-fail
