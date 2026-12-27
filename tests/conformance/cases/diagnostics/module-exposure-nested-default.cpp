/* cf-test
purpose = "Reject a translation-unit-local class in an exported template template parameter default."
clauses = ["basic.link", "module.interface"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module xnested;
namespace { struct Hidden {}; }
export template<template<class = Hidden> class C> struct Visible {}; // cf-fail
