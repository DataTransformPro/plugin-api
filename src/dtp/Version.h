#ifndef DTP_INTERFACEVERSION_H
#define DTP_INTERFACEVERSION_H

// DTP_PLUGIN_VERSION is set in CMakeLists.txt and passed to every consumer of plugin_api.
// Builds an interface IID such as "org.epistatic.PluginInterface/0.9".
#define DTP_PLUGIN_INTERFACE(x) x "/" DTP_PLUGIN_VERSION

#endif  // DTP_INTERFACEVERSION_H
