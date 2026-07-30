import os
from conan import ConanFile
from conan.tools.cmake import CMakeToolchain, CMake, cmake_layout, CMakeDeps
from conan.tools.files import copy


class planetasRecipe(ConanFile):
    name = "planetas"
    version = "0.1"
    package_type = "application"

    # Optional metadata
    license = "<Put the package license here>"
    author = "<Put your name here> <And your email here>"
    url = "<Package recipe repository url here, for issues about the package>"
    description = "<Description of planetas package here>"
    topics = ("<Put some tag here>", "<here>", "<and here>")

    # Binary configuration
    settings = "os", "compiler", "build_type", "arch"

    # Sources are located in the same place as this recipe, copy them to the recipe
    exports_sources = "CMakeLists.txt"

    bindings_cpp_folder = "src/bindings/impl"
    bindings_hpp_folder = "src/bindings/include"

    def layout(self):
        cmake_layout(self)

    def generate(self):
        # make imgui/res copy in project
        copy(self, "*glfw*.cpp", os.path.join(self.dependencies["imgui"].package_folder, "res", "bindings"), os.path.join(self.source_folder, self.bindings_cpp_folder))
        copy(self, "*opengl3*.cpp", os.path.join(self.dependencies["imgui"].package_folder, "res", "bindings"), os.path.join(self.source_folder, self.bindings_cpp_folder))
        copy(self, "*glfw*.h*", os.path.join(self.dependencies["imgui"].package_folder, "res", "bindings"), os.path.join(self.source_folder, self.bindings_hpp_folder))
        copy(self, "*opengl3*.h*", os.path.join(self.dependencies["imgui"].package_folder, "res", "bindings"), os.path.join(self.source_folder, self.bindings_hpp_folder))

        deps = CMakeDeps(self)
        deps.generate()
        tc = CMakeToolchain(self)
        tc.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def package(self):
        cmake = CMake(self)
        cmake.install()

    def requirements(self):
        self.requires("libtiff/[>=4.7.2 <5]")
        self.requires("libjpeg/9f")
        self.requires("libpng/[>=1.6.58 <2]")
        self.requires("libnoise/[>=1.0.0 <2]")
        self.requires("freetype/[>=2.14.3 <3]")
        self.requires("cpputest/[>=4.0 <5]")
        self.requires("jsoncpp/[>=1.9.6 <2]")
        self.requires("glm/[>=1.0.1 <2]")
        self.requires("glfw/[>=3.4 <4]")
        self.requires("glad/[>=2.0.8 <3]")
        self.requires("imguizmo/[>=1.83 <2]")
        self.requires("imgui/[>=1.90.5 <2]")

    def configure(self):
        self.options["glfw"].with_wayland = True
        self.options["glfw"].with_x11 = True

    def compatibility(self):
        if self.settings.compiler == "gcc" and self.settings.compiler.version == "15":
            return [{"settings": [("compiler.version", v)]}
                for v in ("13")]