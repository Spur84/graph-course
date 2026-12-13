#include "graph/problems.hpp"
#include "graph/WeightChanges.hpp"
#include "graph/DistancePreserver.hpp"
#include "graph/VertexBlocks.hpp"
#include "graph/BipartiteMatching.hpp"
#include "graph/SourceSensitivity.hpp"
#include "graph/JohnsonDistances.hpp"
#include "graph/XorSpanningTree.hpp"
#include "graph/StrongComponents.hpp"
#include "graph/MaximumFlow.hpp"
#include "graph/EdgeCover.hpp"
#include "graph/EdgeColoring.hpp"
#include "graph/Planarity.hpp"

namespace course {
void CourseProblems::run(int number, std::istream& input, std::ostream& output) const {
    switch (number) {
        case 1: std::make_unique<detail::WeightChanges>()->execute(input, output); break;
        case 4: std::make_unique<detail::DistancePreserver>()->execute(input, output); break;
        case 5: std::make_unique<detail::VertexBlocks>()->execute(input, output); break;
        case 6: std::make_unique<detail::BipartiteMatching>()->execute(input, output); break;
        case 7: std::make_unique<detail::SourceSensitivity>()->execute(input, output); break;
        case 8: std::make_unique<detail::JohnsonDistances>()->execute(input, output); break;
        case 9: std::make_unique<detail::XorSpanningTree>()->execute(input, output); break;
        case 10: std::make_unique<detail::StrongComponents>()->execute(input, output); break;
        case 11: std::make_unique<detail::MaximumFlow>()->execute(input, output); break;
        case 12: std::make_unique<detail::EdgeCover>()->execute(input, output); break;
        case 13: std::make_unique<detail::EdgeColoring>()->execute(input, output); break;
        case 14: std::make_unique<detail::Planarity>()->execute(input, output); break;
        default: throw std::invalid_argument("unknown OJ problem (2 and 3 are class APIs)");
    }
}
}
