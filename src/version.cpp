#include "writing_style/version.hpp"

namespace writing_style {

std::string_view version() noexcept {
    return WRITING_STYLE_VERSION;
}

}
