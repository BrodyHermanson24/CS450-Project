#ifndef _SHADING_MASK_H_
#define _SHADING_MASK_H_

#include <vector>
#include <cstddef>

class Mesh;

enum class ShadingMode
{
  Highlight,
  Shadow
};

class ShadingMask
{
public:

  // Highlight and shadow masks for each vertex
  void initialize(const Mesh& mesh);

  // Paint highlight or shadow around selected vertex.
  void paint(
    Mesh& mesh,
    size_t centerVertex,
    float radius,
    float strength,
    ShadingMode mode
  );

  // Highlight value for a vertex
  float getHighlight(size_t vertexIndex) const;

  // Shadow value for a vertex
  float getShadow(size_t vertexIndex) const;

private:

  std::vector<float> highlightMask;
  std::vector<float> shadowMask;

};

#endif
