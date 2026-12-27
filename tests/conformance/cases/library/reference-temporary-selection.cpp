/* cf-test
purpose = "Detect a materialized class temporary and distinguish a compatible lvalue conversion and an invalid initialization."
clauses = ["meta.unary.prop", "dcl.init.ref", "over.match.ref"]
years = [23,26]
mode = "constexpr"
*/
#include <type_traits>
struct Source;
struct Target { Target(Source &); };
struct Source { operator Target() const; };
struct View {
  operator Target &() const;
  operator Target();
};
struct Ambiguous;
struct Value { Value(Ambiguous &); };
struct Ambiguous { operator Value(); };
using Ref = const Target &;
static_assert(std::reference_constructs_from_temporary_v<Ref, Source &>);
static_assert(std::reference_converts_from_temporary_v<Ref, Source &>);
static_assert(!std::reference_constructs_from_temporary_v<Ref, View &>);
static_assert(!std::reference_converts_from_temporary_v<Ref, View &>);
static_assert(!std::reference_converts_from_temporary_v<Value &&, Ambiguous &>);
