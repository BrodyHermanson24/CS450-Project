#include "shading_mask.h"

#include "mesh.h"
#include "vertex.h"
#include "edge.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <queue>
#include <utility>
#include <functional>

// Initialize highligh / shadow masks for each mesh vertex
void ShadingMask::initialize(const Mesh& mesh)
{
  highlightMask.assign(mesh.vertices.size(), 0.0f);
  shadowMask.assign(mesh.vertices.size(), 0.0f);
}

// Get hi8ghlight value for a vertex
float ShadingMask::getHighlight(size_t vertexIndex) const
{
  if (vertexIndex >= highlightMask.size())
    return 0.0f;

  return highlightMask[vertexIndex];
}

// Get shadow value for a vertex
float ShadingMask::getShadow(size_t vertexIndex) const
{
  if(vertexIndex >= shadowMask.size())
    return 0.0f;

  return shadowMask[vertexIndex];
}


void ShadingMask::paint(
    Mesh& mesh,
    size_t centerVertex,
    float radius,
    float strength,
    ShadingMode mode)
{
    // Check that the brush settings and vertex are valid.
    if (centerVertex >= mesh.vertices.size() ||
        radius <= 0.0f ||
        highlightMask.size() != mesh.vertices.size() ||
        shadowMask.size() != mesh.vertices.size())
        return;

    const float infinity = std::numeric_limits<float>::infinity();

    // Store the shortest distance from the brush center to each vertex.
    std::vector<float> distances(mesh.vertices.size(), infinity);

    // Priority queue processes the closest vertex first.
    using QueueEntry = std::pair<float, size_t>;

    std::priority_queue<
        QueueEntry,
        std::vector<QueueEntry>,
        std::greater<QueueEntry>
    > queue;

    distances[centerVertex] = 0.0f;
    queue.push({0.0f, centerVertex});

    // Calculate distances across the mesh edges.
    while (!queue.empty())
    {
        float currentDistance = queue.top().first;
        size_t currentIndex = queue.top().second;
        queue.pop();

        if (currentDistance > distances[currentIndex])
            continue;

        if (currentDistance > radius)
            break;

        Vertex* current = mesh.vertices[currentIndex];

        for (Edge* edge : current->edges)
        {
            Vertex* neighbor =
                (edge->vertices[0] == current)
                ? edge->vertices[1]
                : edge->vertices[0];

            float edgeLength = glm::length(
                neighbor->position - current->position
            );

            float newDistance = currentDistance + edgeLength;

            if (newDistance < distances[neighbor->index] &&
                newDistance <= radius)
            {
                distances[neighbor->index] = newDistance;

                queue.push({
                    newDistance,
                    neighbor->index
                });
            }
        }
    }

    // Apply smooth brush falloff to nearby vertices.
    for (size_t i = 0; i < distances.size(); ++i)
    {
        if (distances[i] > radius)
            continue;

        float t = distances[i] / radius;

        // Smoothstep falloff creates gradual transitions.
        float falloff = 1.0f - t * t * (3.0f - 2.0f * t);

        float change = strength * falloff;

        // Changed made from Allen so highlight and shadow can "subtract" from each other instead of just adding them. 
        // Update the selected shading mask. 
        if (mode == ShadingMode::Highlight)
        {
            highlightMask[i] = std::max(0.0f, std::min(1.0f, highlightMask[i] + change));
            shadowMask[i] = std::max(0.0f, shadowMask[i] - change);
        }
        else if (mode == ShadingMode::Shadow)
        {
            shadowMask[i] = std::max(0.0f, std::min(1.0f, shadowMask[i] + change));
            highlightMask[i] = std::max(0.0f, highlightMask[i] - change);
        }

        // Allen's Mask Integration
        // Push the final values straight to the Vertex object
        mesh.vertices[i]->highlight_value = highlightMask[i];
        mesh.vertices[i]->shadow_value = shadowMask[i];
        // ---

        /*  
        // Update the selected shading mask.
        if (mode == ShadingMode::Highlight)
        {
            highlightMask[i] = std::max(
                0.0f,
                std::min(1.0f, highlightMask[i] + change)
            );
        }
        else if (mode == ShadingMode::Shadow)
        {
            shadowMask[i] = std::max(
                0.0f,
                std::min(1.0f, shadowMask[i] + change)
            );
        }
        */
    }
}




  
