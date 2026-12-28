export module semantic_member_type_bad_access;
export template<class T> struct X {
private:
  using Q = T;

public:
  Q f(Q v) { return v; }
};
