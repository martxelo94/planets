#ifndef STDAFX_HPP
#define STDAFX_HPP

// Standard library
#include <array>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <stdexcept>

// Third party dependencies
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

// Engine fundamentals
#include "defines.hpp"
#include "types.hpp"
#include "math/types.hpp"

#include "editor/imgui_utility.hpp"
#if DEBUG_MODE
#include <imgui.h>
#endif

#endif