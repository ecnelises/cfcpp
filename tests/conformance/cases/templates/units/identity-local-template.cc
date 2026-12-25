template<template<class> class Target> int call() { return Target<int>::f(); }
namespace { template<class> struct Local { static int f() { return 30; } }; }
int peer() { return call<Local>(); }
