#ifndef CAVER_GUIGRIDCONTAINER_H
#define CAVER_GUIGRIDCONTAINER_H

#include <vector>
#include <boost/shared_ptr.hpp>
#include "GUIView.h"

namespace Caver {

class GUIGridContainer : public GUIView {
public:
    explicit GUIGridContainer(int columns = 3, float spacing = 8.0f);
    ~GUIGridContainer() override;

    void SetColumns(int columns);
    int Columns() const { return m_columns; }

    void SetHSpacing(float spacing) { m_hSpacing = spacing; }
    float HSpacing() const { return m_hSpacing; }

    void SetVSpacing(float spacing) { m_vSpacing = spacing; }
    float VSpacing() const { return m_vSpacing; }

    void SetSpacing(float hSpacing, float vSpacing);
    void SetSpacing(float uniformSpacing);

    void SetPadding(float top, float right, float bottom, float left);
    void SetPadding(float uniformPadding);

    void SetCellSize(float width, float height);
    Vector2 CellSize() const { return Vector2(m_cellWidth, m_cellHeight); }

    void AddCell(const boost::shared_ptr<GUIView>& view);

    Vector2 SizeThatFits(const Vector2& constrainedSize) const;
    void LayoutSubviews() override;

private:
    int m_columns;
    float m_hSpacing;
    float m_vSpacing;
    float m_paddingTop;
    float m_paddingRight;
    float m_paddingBottom;
    float m_paddingLeft;

    float m_cellWidth;
    float m_cellHeight;
    bool m_explicitCellSize;
};

} // namespace Caver

#endif // CAVER_GUIGRIDCONTAINER_H
