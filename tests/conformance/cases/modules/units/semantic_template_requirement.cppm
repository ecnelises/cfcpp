export module semantic_template_requirement;
export template<class T> struct Box { T field; };
export template<class T> using Ref = T &;
export template<template<class> class C, class T>
concept Names = requires { typename C<T>; };
export template<class T> concept Both = Names<Box, T> && Names<Ref, T>;
