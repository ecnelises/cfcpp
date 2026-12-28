export module semantic_dtor_base;
export template<class Derived, class Base> void end(Derived &obj, Base *) {
  obj.Base::~Base();
}
