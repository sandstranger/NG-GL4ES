#include "glsl_for_es.h"

// glslang and SPIRV-Cross headers straight from the 3rdparty sources that are built into this library:
// a header copy that lags behind them shifts struct layouts (SpvOptions, TBuiltInResource, TShader)
#include <glslang/Public/ShaderLang.h>
#include <glslang/Include/Types.h>
#include <spirv_cross_c.h>
#include <iostream>
#include <fstream>
#include <SPIRV/GlslangToSpv.h>
#include <string>
#include <algorithm>
#include <sstream>
#include <atomic>
#include <mutex>
#include <cstdio>
#include "../../../version.h"

extern "C"
{
#include <stdbool.h>
#include "../logs.h"
}


#ifdef DEBUG
#define DBG(a) a
#else
#define DBG(a)
#endif

std::string GLSLtoGLSLES(const char *glsl_code, GLenum glsl_type, unsigned int essl_version,
                         unsigned int glsl_version,
                         int &return_code);

std::string GLSLtoGLSLES_2(const char *glsl_code, GLenum glsl_type, unsigned int essl_version,
                           int &return_code);

const char *atomicCounterEmulatedWatermark = "// Non-opaque atomic uniform converted to SSBO";


static const TBuiltInResource &GetCachedResources() {
    static TBuiltInResource Resources{};
    static std::once_flag init_flag;
    std::call_once(init_flag, []() {
        Resources.maxLights = 32;
        Resources.maxClipPlanes = 6;
        Resources.maxTextureUnits = 32;
        Resources.maxTextureCoords = 32;
        Resources.maxVertexAttribs = 64;
        Resources.maxVertexUniformComponents = 4096;
        Resources.maxVaryingFloats = 64;
        Resources.maxVertexTextureImageUnits = 32;
        Resources.maxCombinedTextureImageUnits = 80;
        Resources.maxTextureImageUnits = 32;
        Resources.maxFragmentUniformComponents = 4096;
        Resources.maxDrawBuffers = 32;
        Resources.maxVertexUniformVectors = 128;
        Resources.maxVaryingVectors = 8;
        Resources.maxFragmentUniformVectors = 16;
        Resources.maxVertexOutputVectors = 16;
        Resources.maxFragmentInputVectors = 15;
        Resources.minProgramTexelOffset = -8;
        Resources.maxProgramTexelOffset = 7;
        Resources.maxClipDistances = 8;
        Resources.maxComputeWorkGroupCountX = 65535;
        Resources.maxComputeWorkGroupCountY = 65535;
        Resources.maxComputeWorkGroupCountZ = 65535;
        Resources.maxComputeWorkGroupSizeX = 1024;
        Resources.maxComputeWorkGroupSizeY = 1024;
        Resources.maxComputeWorkGroupSizeZ = 64;
        Resources.maxComputeUniformComponents = 1024;
        Resources.maxComputeTextureImageUnits = 16;
        Resources.maxComputeImageUniforms = 8;
        Resources.maxComputeAtomicCounters = 8;
        Resources.maxComputeAtomicCounterBuffers = 1;
        Resources.maxVaryingComponents = 60;
        Resources.maxVertexOutputComponents = 64;
        Resources.maxGeometryInputComponents = 64;
        Resources.maxGeometryOutputComponents = 128;
        Resources.maxFragmentInputComponents = 128;
        Resources.maxImageUnits = 8;
        Resources.maxCombinedImageUnitsAndFragmentOutputs = 8;
        Resources.maxCombinedShaderOutputResources = 8;
        Resources.maxImageSamples = 0;
        Resources.maxVertexImageUniforms = 0;
        Resources.maxTessControlImageUniforms = 0;
        Resources.maxTessEvaluationImageUniforms = 0;
        Resources.maxGeometryImageUniforms = 0;
        Resources.maxFragmentImageUniforms = 8;
        Resources.maxCombinedImageUniforms = 8;
        Resources.maxGeometryTextureImageUnits = 16;
        Resources.maxGeometryOutputVertices = 256;
        Resources.maxGeometryTotalOutputComponents = 1024;
        Resources.maxGeometryUniformComponents = 1024;
        Resources.maxGeometryVaryingComponents = 64;
        Resources.maxTessControlInputComponents = 128;
        Resources.maxTessControlOutputComponents = 128;
        Resources.maxTessControlTextureImageUnits = 16;
        Resources.maxTessControlUniformComponents = 1024;
        Resources.maxTessControlTotalOutputComponents = 4096;
        Resources.maxTessEvaluationInputComponents = 128;
        Resources.maxTessEvaluationOutputComponents = 128;
        Resources.maxTessEvaluationTextureImageUnits = 16;
        Resources.maxTessEvaluationUniformComponents = 1024;
        Resources.maxTessPatchComponents = 120;
        Resources.maxPatchVertices = 32;
        Resources.maxTessGenLevel = 64;
        Resources.maxViewports = 16;
        Resources.maxVertexAtomicCounters = 0;
        Resources.maxTessControlAtomicCounters = 0;
        Resources.maxTessEvaluationAtomicCounters = 0;
        Resources.maxGeometryAtomicCounters = 0;
        Resources.maxFragmentAtomicCounters = 8;
        Resources.maxCombinedAtomicCounters = 8;
        Resources.maxAtomicCounterBindings = 1;
        Resources.maxVertexAtomicCounterBuffers = 0;
        Resources.maxTessControlAtomicCounterBuffers = 0;
        Resources.maxTessEvaluationAtomicCounterBuffers = 0;
        Resources.maxGeometryAtomicCounterBuffers = 0;
        Resources.maxFragmentAtomicCounterBuffers = 1;
        Resources.maxCombinedAtomicCounterBuffers = 1;
        Resources.maxAtomicCounterBufferSize = 16384;
        Resources.maxTransformFeedbackBuffers = 4;
        Resources.maxTransformFeedbackInterleavedComponents = 64;
        Resources.maxCullDistances = 8;
        Resources.maxCombinedClipAndCullDistances = 8;
        Resources.maxSamples = 4;
        Resources.maxMeshOutputVerticesNV = 256;
        Resources.maxMeshOutputPrimitivesNV = 512;
        Resources.maxMeshWorkGroupSizeX_NV = 32;
        Resources.maxMeshWorkGroupSizeY_NV = 1;
        Resources.maxMeshWorkGroupSizeZ_NV = 1;
        Resources.maxTaskWorkGroupSizeX_NV = 32;
        Resources.maxTaskWorkGroupSizeY_NV = 1;
        Resources.maxTaskWorkGroupSizeZ_NV = 1;
        Resources.maxMeshViewCountNV = 4;

        Resources.limits.nonInductiveForLoops = true;
        Resources.limits.whileLoops = true;
        Resources.limits.doWhileLoops = true;
        Resources.limits.generalUniformIndexing = true;
        Resources.limits.generalAttributeMatrixVectorIndexing = true;
        Resources.limits.generalVaryingIndexing = true;
        Resources.limits.generalSamplerIndexing = true;
        Resources.limits.generalVariableIndexing = true;
        Resources.limits.generalConstantMatrixVectorIndexing = true;
    });
    return Resources;
}


int getGLSLVersion(const char *glsl_code) {
    const char *p = glsl_code;
    while (*p) {
        if (p[0] == '#' && strncmp(p, "#version", 8) == 0) {
            p += 8;
            while (*p == ' ' || *p == '\t') p++;
            int version = 0;
            while (*p >= '0' && *p <= '9') {
                version = version * 10 + (*p - '0');
                p++;
            }
            if (version > 0) return version;
        }
        p++;
    }
    return -1;
}


// "precision <qualifier> float;" / "... int;" (a default precision statement)
static bool is_default_float_int_precision(const std::string &line) {
    size_t i = line.find_first_not_of(" \t");
    if (i == std::string::npos || line.compare(i, 9, "precision") != 0) return false;
    i += 9;
    if (i >= line.size() || (line[i] != ' ' && line[i] != '\t')) return false;
    auto word = [&](std::string &w) {
        i = line.find_first_not_of(" \t", i);
        if (i == std::string::npos) return false;
        size_t e = i;
        while (e < line.size() && (std::isalnum((unsigned char) line[e]) || line[e] == '_')) e++;
        w = line.substr(i, e - i);
        i = e;
        return !w.empty();
    };
    std::string qualifier, type;
    if (!word(qualifier) || !word(type)) return false;
    if (qualifier != "lowp" && qualifier != "mediump" && qualifier != "highp") return false;
    if (type != "float" && type != "int") return false;
    i = line.find_first_not_of(" \t", i);
    return i != std::string::npos && line[i] == ';' && line.find_first_not_of(" \t\r", i + 1) == std::string::npos;
}

// highp default precisions for float and int (GL ES fragment shaders have none for float): the output's own
// default precision statements go, highp ones come after the leading preprocessor lines - after the #extension
// directives, which must come before any other token in ESSL 3, and never inside an #if block there.
std::string forceSupporterOutput(const std::string &glslCode) {
    std::string body;
    body.reserve(glslCode.size() + 64);
    size_t insertion = 0;
    bool header = true;
    int depth = 0;
    size_t pos = 0;
    while (pos < glslCode.size()) {
        size_t end = glslCode.find('\n', pos);
        if (end == std::string::npos) end = glslCode.size();
        const std::string line = glslCode.substr(pos, end - pos);
        pos = end + 1;
        if (is_default_float_int_precision(line)) continue;
        if (header) {
            size_t f = line.find_first_not_of(" \t\r");
            if (f != std::string::npos) {
                if (line[f] != '#') {
                    header = false;
                } else {
                    size_t d = line.find_first_not_of(" \t", f + 1);
                    if (d != std::string::npos && line.compare(d, 2, "if") == 0) depth++;	// #if, #ifdef, #ifndef
                    else if (d != std::string::npos && line.compare(d, 5, "endif") == 0 && depth > 0) depth--;
                }
            }
        }
        body.append(line);
        body += '\n';
        if (header && depth == 0) insertion = body.size();
    }
    body.insert(insertion, "precision highp float;\nprecision highp int;\n");
    return body;
}


std::string processOutColorLocations(const std::string &glslCode) {
    std::string result;
    result.reserve(glslCode.size() + 64);

    size_t pos = 0;
    while (pos < glslCode.size()) {
        size_t out_pos = glslCode.find("\nout highp vec4 outColor", pos);
        if (out_pos == std::string::npos) {
            result.append(glslCode, pos, std::string::npos);
            break;
        }

        result.append(glslCode, pos, out_pos - pos);

        size_t num_start = out_pos + 24;
        size_t num_end = num_start;
        while (num_end < glslCode.size() && glslCode[num_end] >= '0' && glslCode[num_end] <= '9') {
            num_end++;
        }

        if (num_end > num_start && num_end < glslCode.size() && glslCode[num_end] == ';') {
            std::string num = glslCode.substr(num_start, num_end - num_start);
            result += "\nlayout(location=" + num + ") out highp vec4 outColor" + num + ";";
            pos = num_end + 1;
        } else {
            result.append(glslCode, out_pos, 1);
            pos = out_pos + 1;
        }
    }

    return result;
}

__attribute__((used)) __attribute__((visibility("default")))
extern "C" char *GLSLtoGLSLES_c(const char *glsl_code, GLenum glsl_type, unsigned int essl_version,
                                unsigned int glsl_version,
                                int *return_code) {
    int tmp_return_code = 0;
    std::string shader = glsl_code;


    size_t pos = 0;
    while ((pos = shader.find("#version", pos)) != std::string::npos) {
        size_t end_pos = shader.find('\n', pos);
        if (end_pos == std::string::npos) end_pos = shader.size();

        std::string line = shader.substr(pos, end_pos - pos);
        if (line.find("300 es") != std::string::npos ||
            line.find("310 es") != std::string::npos ||
            line.find("320 es") != std::string::npos) {
            shader.replace(pos, end_pos - pos, "#version 410");
        }
        pos = end_pos + 1;
    }

    std::string result = GLSLtoGLSLES(shader.c_str(), glsl_type, essl_version, glsl_version,
                                      tmp_return_code);
    *return_code = tmp_return_code;

    char *cstr = (char *) malloc(result.size() + 1);
    if (!cstr) {
        *return_code = -1;
        return nullptr;
    }
    memcpy(cstr, result.c_str(), result.size() + 1);
    return cstr;
}

std::string GLSLtoGLSLES(const char *glsl_code, GLenum glsl_type, unsigned int essl_version,
                         unsigned int glsl_version,
                         int &return_code) {
    return_code = -1;
    std::string converted = GLSLtoGLSLES_2(glsl_code, glsl_type, essl_version, return_code);
    return (return_code >= 0) ? converted : glsl_code;
}

// #line: glslang takes "#line <line> [<source string number>]"; one with a file name (cpp style) needs
// GL_GOOGLE_cpp_style_line_directive, and one before #version breaks the #version rule - those go. The others
// stay, so that glslang's error line numbers are those of the source's parts.
static std::string remove_unsupported_line_directives(const std::string &glsl) {
    std::string out;
    out.reserve(glsl.size());
    bool seenVersion = false;
    size_t pos = 0;
    while (pos < glsl.size()) {
        size_t end = glsl.find('\n', pos);
        const size_t next = (end == std::string::npos) ? glsl.size() : end + 1;
        bool drop = false;
        size_t f = glsl.find_first_not_of(" \t", pos);
        if (f != std::string::npos && f < next && glsl[f] == '#') {
            size_t d = glsl.find_first_not_of(" \t", f + 1);
            if (d != std::string::npos && d < next && glsl.compare(d, 7, "version") == 0) {
                seenVersion = true;
            } else if (d != std::string::npos && d < next && glsl.compare(d, 4, "line") == 0 &&
                       (d + 4 >= next || !(std::isalnum((unsigned char) glsl[d + 4]) || glsl[d + 4] == '_'))) {
                drop = !seenVersion;
                for (size_t k = d + 4; k < next && !drop; k++) {
                    const char c = glsl[k];
                    if (!std::isdigit((unsigned char) c) && c != ' ' && c != '\t' && c != '\r' && c != '\n')
                        drop = true;
                }
            }
        }
        if (!drop) out.append(glsl, pos, next - pos);
        pos = next;
    }
    return out;
}

static inline void replace_all(std::string &str, const std::string &from, const std::string &to) {
    size_t start_pos = 0;
    while ((start_pos = str.find(from, start_pos)) != std::string::npos) {
        str.replace(start_pos, from.length(), to);
        start_pos += to.length();
    }
}

static size_t find_insertion_point(const std::string &glsl) {
    size_t pos = 0;
    size_t insertion_point = 0;

    size_t version_pos = glsl.find("#version");
    if (version_pos != std::string::npos) {
        size_t version_end = glsl.find('\n', version_pos);
        if (version_end == std::string::npos) {
            version_end = glsl.length();
        } else {
            version_end++;
        }
        insertion_point = version_end;
        pos = version_end;
    }

    while (pos < glsl.length()) {
        size_t line_begin = pos;
        while (pos < glsl.length() && std::isspace(glsl[pos])) {
            pos++;
        }
        if (pos >= glsl.length()) break;

        if (glsl[pos] == '#') {
            pos++;
            while (pos < glsl.length() && std::isspace(glsl[pos])) {
                pos++;
            }
            if (glsl.compare(pos, 9, "extension") == 0) {
                size_t ext_end = glsl.find('\n', pos);
                if (ext_end == std::string::npos) {
                    ext_end = glsl.length();
                } else {
                    ext_end++;
                }
                insertion_point = ext_end;
                pos = ext_end;
            } else {
                break;
            }
        } else {
            break;
        }
    }

    return insertion_point;
}


bool process_non_opaque_atomic_to_ssbo(std::string &source) {
    if (source.find("atomicCounter") == std::string::npos) return false;

    std::set<std::string> atomic_vars;
    std::map<std::string, std::string> binding_map;


    size_t pos = 0;
    while ((pos = source.find("uniform atomic_uint", pos)) != std::string::npos) {

        size_t layout_start = source.rfind("layout(", pos);
        if (layout_start == std::string::npos || pos - layout_start > 100) {
            pos += 18;
            continue;
        }

        size_t layout_end = source.find(')', layout_start);
        if (layout_end == std::string::npos || layout_end > pos) {
            pos += 18;
            continue;
        }

        std::string layout_content = source.substr(layout_start + 7, layout_end - layout_start - 7);


        size_t binding_pos = layout_content.find("binding");
        if (binding_pos == std::string::npos) {
            pos += 18;
            continue;
        }

        size_t num_start = binding_pos + 7;
        while (num_start < layout_content.size() &&
               (layout_content[num_start] == ' ' || layout_content[num_start] == '\t' ||
                layout_content[num_start] == '=')) {
            num_start++;
        }

        size_t num_end = num_start;
        while (num_end < layout_content.size() &&
               layout_content[num_end] >= '0' && layout_content[num_end] <= '9') {
            num_end++;
        }

        if (num_end == num_start) {
            pos += 18;
            continue;
        }

        std::string binding = layout_content.substr(num_start, num_end - num_start);


        size_t var_start = pos + 18;
        while (var_start < source.size() && std::isspace(source[var_start])) {
            var_start++;
        }

        size_t var_end = var_start;
        while (var_end < source.size() &&
               (std::isalnum(source[var_end]) || source[var_end] == '_')) {
            var_end++;
        }

        if (var_end == var_start) {
            pos += 18;
            continue;
        }

        std::string var = source.substr(var_start, var_end - var_start);


        size_t semicolon = source.find(';', var_end);
        if (semicolon == std::string::npos) {
            pos += 18;
            continue;
        }

        atomic_vars.insert(var);
        binding_map[var] = binding;

        std::string repl =
                "layout(std430, binding=" + binding + ") buffer AtomicCounterSSBO_" + binding +
                " {\n    uint " + var + ";\n};\n";

        source.replace(layout_start, semicolon - layout_start + 1, repl);
        pos = layout_start + repl.size();
    }

    if (atomic_vars.empty()) return true;

    for (auto &var: atomic_vars) {

        std::string search = "atomicCounterIncrement(" + var + ")";
        std::string replace = "atomicAdd(" + var + ", 1u)";
        size_t p = 0;
        while ((p = source.find(search, p)) != std::string::npos) {
            source.replace(p, search.size(), replace);
            p += replace.size();
        }


        search = "atomicCounterDecrement(" + var + ")";
        replace = "atomicAdd(" + var + ", uint(-1))";
        p = 0;
        while ((p = source.find(search, p)) != std::string::npos) {
            source.replace(p, search.size(), replace);
            p += replace.size();
        }


        search = "atomicCounterAdd(" + var + ",";
        replace = "atomicAdd(" + var + ",";
        p = 0;
        while ((p = source.find(search, p)) != std::string::npos) {
            source.replace(p, search.size(), replace);
            p += replace.size();
        }


        search = "atomicCounter(" + var + ")";
        p = 0;
        while ((p = source.find(search, p)) != std::string::npos) {
            source.replace(p, search.size(), var);
            p += var.size();
        }
    }


    size_t p = 0;
    while ((p = source.find("atomicAdd(", p)) != std::string::npos) {
        size_t semicolon = source.find(';', p);
        if (semicolon != std::string::npos) {
            source.insert(semicolon + 1, "\n    memoryBarrierBuffer();");
            p = semicolon + 25;
        } else {
            p += 10;
        }
    }

    source += "\n" + std::string(atomicCounterEmulatedWatermark);
    return true;
}


static void inject_textureQueryLod(std::string &glsl) {
    if (glsl.find("textureQueryLod") == std::string::npos) {
        return;
    }
    if (glsl.find("mg_textureQueryLod") != std::string::npos) {
        return;
    }

    const std::string textureQueryLodImpl = R"(
#define textureQueryLod mg_textureQueryLod

vec2 mg_textureQueryLod(sampler2D tex, vec2 uv) {
    vec2 texSizeF = vec2(textureSize(tex, 0));
    vec2 dFdx_uv = dFdx(uv * texSizeF);
    vec2 dFdy_uv = dFdy(uv * texSizeF);
    float maxDerivative = max(length(dFdx_uv), length(dFdy_uv));
    float lod = log2(maxDerivative);
    return vec2(lod);
}
)";

    size_t insertPos = find_insertion_point(glsl);
    glsl.insert(insertPos, "\n" + textureQueryLodImpl + "\n");
}


#define xstr(s) str(s)
#define str(s) #s

void inject_ngg_macro_definition(std::string &glslCode) {
    std::string macro_definitions = "\n#define NGG_NGG\n"
                                    "#define NGG_NGG_VERSION " xstr(MAJOR) xstr(MINOR) xstr(
                                            REVISION) "\n";

    size_t versionPos = glslCode.rfind("#version");
    size_t insertionPos = 0;

    if (versionPos != std::string::npos) {
        size_t nextNewline = glslCode.find('\n', versionPos);
        insertionPos = (nextNewline != std::string::npos) ? nextNewline + 1 : glslCode.length();
    } else {
        size_t firstNewline = glslCode.find('\n');
        insertionPos = (firstNewline != std::string::npos) ? firstNewline + 1 : 0;
    }

    glslCode.insert(insertionPos, macro_definitions);
}

std::string
preprocess_glsl(const std::string &glsl, GLenum shaderType, bool *atomicCounterEmulated) {
    std::string ret = glsl;
    ret = remove_unsupported_line_directives(ret);
    replace_all(ret, "#ifdef GL_ARB_derivative_control", "#if 0");
    replace_all(ret, "#ifndef GL_ARB_derivative_control", "#if 1");

    inject_textureQueryLod(ret);

    inject_ngg_macro_definition(ret);

    *atomicCounterEmulated = process_non_opaque_atomic_to_ssbo(ret);
    return ret;
}

int get_or_add_glsl_version(std::string &glsl) {
    int glsl_version = getGLSLVersion(glsl.c_str());
    if (glsl_version == -1) {
        glsl_version = 140;
        glsl.insert(0, "#version 140\n");
    }
    return glsl_version;
}


// A shader glslang or SPIRV-Cross refused, numbered as glslang counts its lines (from 1) and cut into
// pieces __android_log_print keeps whole (it formats into a 1 KB buffer).
static void log_numbered_source(const char *what, const std::string &source) {
    SHUT_LOGD("%s:", what);
    std::string chunk;
    int line = 1;
    size_t pos = 0;
    while (pos <= source.size()) {
        size_t end = source.find('\n', pos);
        if (end == std::string::npos) end = source.size();
        char number[16];
        snprintf(number, sizeof(number), "%4d: ", line++);
        chunk += number;
        chunk.append(source, pos, end - pos);
        chunk += '\n';
        pos = end + 1;
        if (chunk.size() > 700 || pos > source.size()) {
            SHUT_LOGD("%s", chunk.c_str());
            chunk.clear();
        }
    }
}

std::vector<unsigned int>
glsl_to_spirv(GLenum shader_type, int glsl_version, const char *const *shader_src,
              int &errc) {
    EShLanguage shader_language;
    switch (shader_type) {
        case GL_VERTEX_SHADER:
            shader_language = EShLanguage::EShLangVertex;
            break;
        case GL_FRAGMENT_SHADER:
            shader_language = EShLanguage::EShLangFragment;
            break;
        case GL_COMPUTE_SHADER:
            shader_language = EShLanguage::EShLangCompute;
            break;
        case GL_TESS_CONTROL_SHADER:
            shader_language = EShLanguage::EShLangTessControl;
            break;
        case GL_TESS_EVALUATION_SHADER:
            shader_language = EShLanguage::EShLangTessEvaluation;
            break;
        case GL_GEOMETRY_SHADER:
            shader_language = EShLanguage::EShLangGeometry;
            break;
        default:
            errc = -1;
            return {};
    }

    glslang::TShader shader(shader_language);
    shader.setStrings(shader_src, 1);

    using namespace glslang;
    shader.setEnvInput(EShSourceGlsl, shader_language, EShClientVulkan, glsl_version);
    shader.setEnvClient(EShClientOpenGL, EShTargetOpenGL_450);
    shader.setEnvTarget(EShTargetSpv, EShTargetSpv_1_5);
    // Needed at parse time, not only for an I/O mapping: without them glslang rejects every varying without
    // a location and every sampler without a binding (SPIR-V rules), and the renderers' shaders have none.
    shader.setAutoMapLocations(true);
    shader.setAutoMapBindings(true);

    const TBuiltInResource &resources = GetCachedResources();

    if (!shader.parse(&resources, glsl_version, true, EShMsgDefault)) {
        SHUT_LOGD("glslang: GLSL Compiling ERROR: \n%s", shader.getInfoLog());
        log_numbered_source("glslang: the shader it refused", shader_src[0]);
        errc = -1;
        return {};
    }
    DBG(SHUT_LOGD("GLSL Compiled to SPIRV.");)

    glslang::TProgram program;
    program.addShader(&shader);

    if (!program.link(EShMsgDefault)) {
        SHUT_LOGD("glslang: GLSL Linking ERROR: \n%s", program.getInfoLog());
        log_numbered_source("glslang: the shader it refused", shader_src[0]);
        errc = -1;
        return {};
    }
    DBG(SHUT_LOGD("GLSL Linked.");)

    // No SPIRV-Tools optimizer, neither here nor before SPIRV-Cross (spirv_to_essl). Since glslang uses
    // spirv-tools' own pass lists, optimizeSize includes dead member elimination: the unused members of a
    // uniform block go, the others keep their offsets, and a block that no longer starts at offset 0 cannot
    // be written in GLSL ES (no layout(offset)) - SPIRV-Cross refused every material fragment shader of the
    // GL renderer. Without it the blocks stay whole (the layout the renderer fills) and the conversion
    // takes about half the time; the driver optimizes the result anyway.
    std::vector<unsigned int> spirv_code;
    glslang::SpvOptions spvOptions;
    spvOptions.disableOptimizer = true;
    spvOptions.optimizeSize = false;
    spvOptions.stripDebugInfo = false;
    glslang::GlslangToSpv(*program.getIntermediate(shader_language), spirv_code, &spvOptions);
    errc = 0;
    return spirv_code;
}


std::string
spirv_to_essl(const std::vector<uint32_t> &spirv, unsigned int essl_version, int &errc) {

    // (glslang's SPIR-V as it is: see glsl_to_spirv about the optimizer)
    spvc_context context = nullptr;
    spvc_parsed_ir ir = nullptr;
    spvc_compiler compiler_glsl = nullptr;
    spvc_compiler_options options = nullptr;
    spvc_resources resources = nullptr;
    const char *result = nullptr;


    spvc_result spvc_err = spvc_context_create(&context);
    if (spvc_err != SPVC_SUCCESS || !context) {
        SHUT_LOGD("Error: spvc_context_create failed: %d", spvc_err);
        errc = -1;
        return "";
    }

    spvc_err = spvc_context_parse_spirv(context, spirv.data(), spirv.size(), &ir);
    if (spvc_err != SPVC_SUCCESS || !ir) {
        SHUT_LOGD("Error: spvc_context_parse_spirv failed: %d: %s", spvc_err, spvc_context_get_last_error_string(context));
        errc = -1;
        spvc_context_destroy(context);
        return "";
    }

    spvc_err = spvc_context_create_compiler(context, SPVC_BACKEND_GLSL, ir,
                                            SPVC_CAPTURE_MODE_TAKE_OWNERSHIP, &compiler_glsl);
    if (spvc_err != SPVC_SUCCESS || !compiler_glsl) {
        SHUT_LOGD("Error: spvc_context_create_compiler failed: %d", spvc_err);
        errc = -1;
        spvc_context_destroy(context);
        return "";
    }

    spvc_err = spvc_compiler_create_shader_resources(compiler_glsl, &resources);
    if (spvc_err != SPVC_SUCCESS) {
        SHUT_LOGD("Error: spvc_compiler_create_shader_resources failed: %d", spvc_err);
        errc = -1;
        spvc_context_destroy(context);
        return "";
    }

    spvc_err = spvc_compiler_create_compiler_options(compiler_glsl, &options);
    if (spvc_err != SPVC_SUCCESS || !options) {
        SHUT_LOGD("Error: spvc_compiler_create_compiler_options failed: %d", spvc_err);
        errc = -1;
        spvc_context_destroy(context);
        return "";
    }

    spvc_err = spvc_compiler_options_set_uint(options, SPVC_COMPILER_OPTION_GLSL_VERSION,
                                              essl_version >= 300 ? essl_version : 300);
    if (spvc_err != SPVC_SUCCESS) {
        SHUT_LOGD("Error: spvc_compiler_options_set_uint failed: %d", spvc_err);
        errc = -1;
        spvc_context_destroy(context);
        return "";
    }

    spvc_err = spvc_compiler_options_set_bool(options, SPVC_COMPILER_OPTION_GLSL_ES, SPVC_TRUE);
    if (spvc_err != SPVC_SUCCESS) {
        SHUT_LOGD("Error: spvc_compiler_options_set_bool failed: %d", spvc_err);
        errc = -1;
        spvc_context_destroy(context);
        return "";
    }

    spvc_err = spvc_compiler_install_compiler_options(compiler_glsl, options);
    if (spvc_err != SPVC_SUCCESS) {
        SHUT_LOGD("Error: spvc_compiler_install_compiler_options failed: %d", spvc_err);
        errc = -1;
        spvc_context_destroy(context);
        return "";
    }

    spvc_err = spvc_compiler_compile(compiler_glsl, &result);
    if (spvc_err != SPVC_SUCCESS || !result) {
        SHUT_LOGD("Error: spvc_compiler_compile failed: %d: %s", spvc_err, spvc_context_get_last_error_string(context));
        errc = -1;
        spvc_context_destroy(context);
        return "";
    }

    std::string essl = result;
    spvc_context_destroy(context);
    errc = 0;
    return essl;
}


static std::once_flag glslang_init_flag;

std::string GLSLtoGLSLES_2(const char *glsl_code, GLenum glsl_type, unsigned int essl_version,
                           int &return_code) {
    std::call_once(glslang_init_flag, []() {
        glslang::InitializeProcess();
    });

    bool atomicCounterEmulated = false;
    std::string correct_glsl_str = preprocess_glsl(glsl_code, glsl_type, &atomicCounterEmulated);
    DBG(SHUT_LOGD("Firstly converted GLSL:\n%s", correct_glsl_str.c_str()))
    int glsl_version = get_or_add_glsl_version(correct_glsl_str);

    const char *s[] = {correct_glsl_str.c_str()};
    int errc = 0;
    std::vector<unsigned int> spirv_code = glsl_to_spirv(glsl_type, glsl_version, s, errc);
    if (errc != 0) {
        return_code = -1;
        SHUT_LOGD("Error compiling GLSL to SPIR-V: %d", errc);
        return "";
    }
    errc = 0;
    std::string essl = spirv_to_essl(spirv_code, essl_version, errc);
    if (errc != 0) {
        return_code = -2;
        return "";
    }

    essl = processOutColorLocations(essl);
    essl = forceSupporterOutput(essl);

    DBG(SHUT_LOGD("Originally GLSL to GLSL ES Complete: \n%s", essl.c_str()))
    return_code = errc;
    if (return_code == 0) {
        return_code = atomicCounterEmulated ? 1 : 0;
    }
    return essl;
}

static bool starts_with(const std::string &s, const char *p) {
    return s.compare(0, strlen(p), p) == 0;
}

static bool is_word_char(char c) {
    return std::isalnum((unsigned char) c) || c == '_';
}

static std::string
replace_all_word(const std::string &s, const std::string &from, const std::string &to) {
    if (from.empty()) return s;

    std::string out;
    out.reserve(s.size());

    size_t i = 0;

    while (i < s.size()) {
        size_t pos = s.find(from, i);

        if (pos == std::string::npos) {
            out.append(s, i, std::string::npos);
            break;
        }

        out.append(s, i, pos - i);

        bool left_ok = (pos == 0) || !is_word_char(s[pos - 1]);
        bool right_ok = (pos + from.size() >= s.size()) || !is_word_char(s[pos + from.size()]);

        if (left_ok && right_ok) {
            out += to;
        } else {
            out.append(from);
        }

        i = pos + from.size();
    }

    return out;
}


extern std::atomic<bool> g_nohighp;


static std::string fix_precisions(const std::string &in) {
    using namespace std;
    const string mediump_precision = "mediump";
    const string highp_precision = "highp";
    const string precision_touse = g_nohighp.load() ? mediump_precision : highp_precision;
    const string input_string = replace_all_word(in, g_nohighp.load() ? highp_precision
                                                                      : mediump_precision,
                                                 precision_touse);

    string out;
    out.reserve(input_string.size() + 64);

    bool has_precision = false;
    size_t pos = 0;

    while (pos < input_string.size()) {
        size_t line_end = input_string.find('\n', pos);
        if (line_end == std::string::npos) line_end = input_string.size();

        string line = input_string.substr(pos, line_end - pos);


        size_t i = 0;
        while (i < line.size() && isspace((unsigned char) line[i])) i++;
        string trimmed = line.substr(i);

        if (starts_with(trimmed, "precision")) {
            if (trimmed.find(precision_touse) != string::npos) {
                if (!has_precision) {
                    out += "precision " + precision_touse + " float;\n";
                    out += "precision " + precision_touse + " int;\n";
                    has_precision = true;
                }
            }
            pos = line_end + 1;
            continue;
        }

        out += line;
        out += '\n';
        pos = line_end + 1;
    }

    return out;
}

extern "C" char *sanitize_glsl(const char *inputString) {
    std::string in = fix_precisions(inputString);
    std::string out;
    out.reserve(in.size());

    bool prev_space = false;
    bool prev_newline = true;

    for (size_t i = 0; i < in.size(); i++) {
        char c = in[i];

        if (c == '\r')
            continue;

        if (c == '\n') {
            if (!prev_newline) {
                out += '\n';
                prev_newline = true;
            }
            prev_space = false;
            continue;
        }

        if (std::isspace((unsigned char) c)) {
            if (!prev_space && !prev_newline) {
                out += ' ';
                prev_space = true;
            }
            continue;
        }

        out += c;
        prev_space = false;
        prev_newline = false;
    }

    while (!out.empty() && (out.back() == '\n' || out.back() == ' '))
        out.pop_back();

    return strdup(out.c_str());
}