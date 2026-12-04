#pragma once

#include <memory>
#include <vector>

namespace myrmo {
class JsonStructCreator {
    public:
        explicit JsonStructCreator();

        enum class SectionType;

        struct Component;
        struct Section;
        template <typename S, typename T> struct Field;

        [[nodiscard]] std::shared_ptr<const Section> getRootSection() const noexcept;

    private:
        void createComponents() noexcept;
        void linkComponents() noexcept;

        std::vector<std::unique_ptr<Component>> all_fields; // /!\ This vector must only contain Fields
        std::vector<std::unique_ptr<Section>> all_sections;

        std::shared_ptr<Section> root_section_;
};
}
