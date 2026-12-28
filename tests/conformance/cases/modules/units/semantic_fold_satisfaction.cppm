export module semantic_fold_satisfaction;

export template<class... Ts> concept Any = (Ts::ok || ...);
export template<class... Ts> concept All = (... && Ts::ok);
export template<class... Ts> concept Init = (true || ... || Ts::ok);
export template<class... Ts> concept Tail = (Ts::ok || ... || true);
export template<class... Ts> concept SomeBoth = ((Ts::ok && Ts::check) || ...);
