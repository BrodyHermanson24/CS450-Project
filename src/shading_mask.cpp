#include "shading_mask.h"

#include "mesh.h"
#include "vertex.h"
#include "edge.h"

#include <algorithm>
#include <cmath>
#include <limits>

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
