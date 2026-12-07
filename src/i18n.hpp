#pragma once

#include <string>

// Czech is selected automatically for Czech system locales. Set
// LIVINGDECK_LANG=en or LIVINGDECK_LANG=cs to override the system locale.
bool isCzech();
std::string localizeText(const std::string& text);
