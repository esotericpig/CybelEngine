/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_WRAPS_OPENGL_H_
#define CYBEL_WRAPS_OPENGL_H_

#include "cybel/global.h"

#if defined(CYBEL_RENDERER_GL)
  #if defined(CYBEL_PLATFORM_MACOS)
    #ifndef GL_SILENCE_DEPRECATION
    #define GL_SILENCE_DEPRECATION
    #endif

    // IWYU pragma: begin_exports
    #include <GL/glew.h>
    #include <OpenGL/glu.h>
    // IWYU pragma: end_exports
  #elif defined(CYBEL_PLATFORM_WINDOWS)
    #ifndef WIN32_LEAN_AND_MEAN
    #define WIN32_LEAN_AND_MEAN
    #endif
    #ifndef NOMINMAX
    #define NOMINMAX
    #endif

    // IWYU pragma: begin_exports
    #include <windows.h>
    #include <GL/glew.h>
    #include <GL/glu.h>
    // IWYU pragma: end_exports
  #else // CYBEL_PLATFORM_LINUX
    // IWYU pragma: begin_exports
    #include <GL/glew.h>
    #include <GL/glu.h>
    // IWYU pragma: end_exports
  #endif
#endif

// IWYU pragma: begin_exports
#include <SDL2/SDL_opengl.h>
// IWYU pragma: end_exports

#if defined(CYBEL_RENDERER_GLES)
  #if defined(CYBEL_PLATFORM_MACOS)
    // IWYU pragma: begin_exports
    #include <OpenGLES/ES3/gl.h>
    // IWYU pragma: end_exports
  #else
    // IWYU pragma: begin_exports
    #include <GLES3/gl3.h>
    // IWYU pragma: end_exports
  #endif

  // Can't use GLEW in GLES, so using a dummy stub.
  #include "cybel/stubs/glew_stub.h" // IWYU pragma: export
#endif

#endif
