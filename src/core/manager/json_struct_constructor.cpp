#include "json_struct_constructor.hpp"

#include <cassert>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "settings.hpp"

namespace myrmo {

//Public
enum class JsonStructCreator::SectionType {
    Dict,
    List
};

struct JsonStructCreator::Component {
    std::string path;
    std::string name;

    explicit Component(std::string path) noexcept : path(std::move(path)) {
        assert(path.back() != '/');
        if (const std::size_t found = path.rfind('/'); found != std::string::npos) {
            name = path.substr(found + 1);
        }
    }
    virtual ~Component();

    // TODO: add a virtual method useful for the reading part
};

struct JsonStructCreator::Section : Component {
    std::vector<std::unique_ptr<Component>> childs;
    SectionType type;

    Section(std::string path, const SectionType type) noexcept :
    Component(std::move(path)),
    type(type) {}

    void addChild(const Component& child) noexcept {
        childs.push_back(std::make_unique<Component>(child));
    }
};

template <typename S, typename T>
struct JsonStructCreator::Field : Component {
    T S::* setting_member;
    std::optional<T> default_value = std::nullopt;

    Field(std::string path, T S::* member, std::optional<T> default_value = std::nullopt) noexcept :
    Component(std::move(path)),
    setting_member(member),
    default_value(default_value) {}
};


JsonStructCreator::JsonStructCreator() {
    root_section_ = std::make_unique<Section>(Section{"simulation", SectionType::Dict});

    createComponents();
    linkComponents();
}

std::shared_ptr<const JsonStructCreator::Section> JsonStructCreator::getRootSection() const noexcept {
    return root_section_;
}


// Private

void JsonStructCreator::createComponents() noexcept {

}

void JsonStructCreator::linkComponents() noexcept {

}

}
