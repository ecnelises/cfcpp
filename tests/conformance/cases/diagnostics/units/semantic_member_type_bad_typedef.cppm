export module semantic_member_type_bad_typedef;
export template<class T> struct X {
  typedef T *P, A[2];
  P p;
  A a;
};
