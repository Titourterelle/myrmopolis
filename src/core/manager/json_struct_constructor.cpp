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

    explicit Component(const std::string& full_name) noexcept {
        const std::size_t found = full_name.rfind('/');

        assert(full_name.back() != '/');
        assert(found != std::string::npos);

        name = full_name.substr(found + 1);
        path = full_name.substr(0, found);
    }
    virtual ~Component();

    // TODO: add a virtual method useful for the reading part
};

struct JsonStructCreator::Section : Component {
    std::vector<std::unique_ptr<Component>> childs;
    SectionType type;

    Section(const std::string& full_name, const SectionType type) noexcept :
    Component(full_name),
    type(type) {}

    void addChild(const Component& child) noexcept {
        childs.push_back(std::make_unique<Component>(child));
    }
};

template <typename S, typename T>
struct JsonStructCreator::Field : Component {
    T S::* setting_member;
    std::optional<T> default_value = std::nullopt;

    Field(const std::string& full_name, T S::* member, std::optional<T> default_value = std::nullopt) noexcept :
    Component(full_name),
    setting_member(member),
    default_value(default_value) {}
};


JsonStructCreator::JsonStructCreator() {
    root_section_ = std::make_unique<Section>(Section{"/", SectionType::Dict});

    all_fields.clear();
    all_sections.clear();

    createComponents();
    linkComponents();
}

std::shared_ptr<const JsonStructCreator::Section> JsonStructCreator::getRootSection() const noexcept {
    return root_section_;
}


// Private

void JsonStructCreator::createComponents() noexcept {
    // You can modify the expected configuration file for the simulation here

    addSection("/simulation", SectionType::Dict);
    addSection("/simulation/board", SectionType::Dict);
    addSection("/simulation/colonies", SectionType::List);


    addField("/simulation/number-of-boards", &SimulationSettings::number_of_boards, 1);

    addField("/simulation/board/row", &BoardSettings::row);
    addField("/simulation/board/column", &BoardSettings::column);
    addField("/simulation/board/seed", &BoardSettings::seed);
    addField("/simulation/board/food-abundance", &BoardSettings::food_abundance, 0.25);

    addField("/simulation/colonies/name", &ColonySettings::name, "");
    addField("/simulation/colonies/initial-ants", &ColonySettings::initial_number_of_ants, 20);
}

void JsonStructCreator::linkComponents() noexcept {
    // TODO: Create the tree with every component
}

template<typename S, typename T>
void JsonStructCreator::addField(const std::string& full_name, T S::* member, const std::type_identity_t<std::optional<T>>& default_value) noexcept {
    all_fields.push_back(std::make_unique<Field<S, T>>(full_name, member, default_value));
}

void JsonStructCreator::addSection(const std::string& full_name, const SectionType& type) noexcept {
    all_sections.push_back(std::make_unique<Section>(full_name, type));
}

}
