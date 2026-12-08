# PlatformIO builds the existing test translation units, not copies of them.
# Normal builds keep the example/serial firmware entry point.
Import("env")

if "test" in env["BUILD_TYPE"]:
    sources = ["+<src/rasta.cpp>"]
    if env["PIOENV"] == "native":
        sources += [
            "+<test/*/*.cpp>",
            "+<test/primitive_edges.cpp>",
            "+<test/text_edges.cpp>",
            "+<test/vendor/stb_png.c>",
        ]
    env.Replace(SRC_FILTER=sources)
