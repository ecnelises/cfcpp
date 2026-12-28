export module semantic_adl_fold;

export template<class... T> int run(T... x) { return (pick(x) + ...); }
