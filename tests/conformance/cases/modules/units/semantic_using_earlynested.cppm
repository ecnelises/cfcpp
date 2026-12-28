export module semantic_using_earlynested;
namespace A {
export inline int pick(long) { return 42; }
} // namespace A
namespace B {
export using A::pick;
}
namespace C {
export using B::pick;
}
namespace A {
export inline int pick(int) { return 0; }
} // namespace A
