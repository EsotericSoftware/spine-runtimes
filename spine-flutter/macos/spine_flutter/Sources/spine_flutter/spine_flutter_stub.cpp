// Ensures SwiftPM compiles a C++ object file for the spine_flutter dynamic
// framework target when sources are provided by the SpineC dependency.
extern "C" void _spine_flutter_spm_stub(void) {}
