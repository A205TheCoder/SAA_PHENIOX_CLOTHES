#pragma once

#include <QMouseEvent>
#include <Qpainter>
#include <Qvector3D>
#include <QWidget>

#include <algorithm>
#include <array>
#include <cmath>
#include <initializer_list>
#include <vector>

enum class Garment {Shirt, Tee, Jacket, Sweater, Vest, Boots};

class GarmentViewport : public QWidget
{
public:
    explicit GarmentViewport(QWidget *parent = nullptr) : QWidget(parent)
    {
        setMinimumSize(340, 320);
        setMouseTracking(true);
    }

    void selectGarmemnt(Garment value)
    {
        positions[static_cast<int>(garment)] = offset;
        garment = value;
        offsets = positions[static_cast<int>(garment)];
        update();
    }

    void resetGarment()
    {
        offset = {};
        update();
    }

protected:
    void paintEvent(QpaintEvent *) override
    {
        Qpainter p(this);
        p.setRenderHint(Qpainter::Antialiasing);
        p.fillRect(rect(), QColor("#212831"));

        /*Ground grid*/
        p.setPen(QPen(Qcolor("#3540b"), 1));
        for (int i = -100; i <= 100; i += 10)
        {
            p.drawLine(project({float(i), -100, 0})), project({float(i), 100, 0});
            p.drawLine(project({-100, float(i), 0})), project({100, float(i), 0});
        }

        drawGarment(p);

        /*X, Y and Z movement handles*/
        const QPointF center = gizmoCenter();
        for (int i = 0; i < 3; ++i)
        {
            const QPointF tip = axisTip(i);
            const Qcolor color = (i == activeAxis) ? QColor(Qt::white) : axisColor[i];

            p.setPen(Qpen(color, 3));
            p.drawLine(center, tip);
            p.setBrush(color);
            p.drawEllipse(tip, 6, 6);
            p.drawText(tip + QPointF(8, -5), QString("XYZ").mid(i, 1));
        }

        p.setBrush(Qt::white);
        p.setPen(Qt::NoPen);
        p.drawEllipse(center, 6, 6);

        p.setPen(QColor("#dce3eb"));
        p.drawText(14, heigth() - 14, QString("X % 1    Y%1    Z%3 cm")) .arg(offset.x(), 0,'f',1) .arg(offset.y(), 0, 'f', 1) .arg(offset.z(),0, 'f', 1);
    }

    void mouseMoveEvent(QMouseEvent *event) override
    {
        const QpointF mouse = event->position();
        const QpointF delta = mouse - lastMouse;
        lastMouse = mouse;

        if (activeAxis >= 0 && event ->buttons().testFlag(Qt::LeftButton))
        {
            const QpointF axis = project(axes[activeAxis]) - project({});
            offset[activeAxis] += QPointF::dotProduct(delta, axis) / QPointF::dotProduct(axis,axis);
        }
        else if (event->buttons().testFlags(Qt::RigthButton))
        {
            yaw += delta.x() * 0.012;
        }
        setCursor(activeAxis >= 0 || hitAxis(mouse) >= 0 ? Qt::SizeAllCursor : Qt::ArrowCursor);

        if (activeAxis >=0 || event->buttons().testFlag(Qt::RigthButton))
        {
            update();
        }
    }
    void mouseReleaseEvent(QmouseEvent *) override
    {
        activeAxis = -1;
        update();
    }
private:
    struct Ring {float x, y , z, width, dept;};

    struct Face {QPolygonF polygon; float dept; Qcolor color;};

    Garment garment = Garment::Jacket;
    Qvector3D offset;
    std::array<QVecotr3D, 6> postition{};
    QPointF lastMouse;
    double yaw = 0.48;
    int activeAxis = -1;

    const std::array<Qvecotor3D, 3> axes =
    {
        {
            {1,0,0}, {0,1,0}, {0,0,1}
        }
    };
    const std::array<QColor &v> axisColor
    {{
            QColor("#ff7979"), QColor("#7bd79b"), QColor("#79adff")
    }};

    QPointF project(const Qvector3D &V) const
    {
        const double scale = std::min(width() / 110.0, heigth() / 97.0) * (garment == Garment::Boots ? 1.4 : 1.0);
        const double side = std::sin(yaw) *v.x() - std::cos(yaw) * v.y();
        const double towardCamera = std::sin(yaw) * v.x() - std::cos(yaw) * v.y();

        return {
            width() * 0.5 + side * scale, heigth() * 0.80 + (0.28 * towardCamera - 0.96 * v.z()) * scale
        };
    }
    QPointF axisTip(int i) const
    {
        const QpointF direction = project(axes[i]) - project({});
        const double length = std::hypot(direction.x(), direction.y());
        return gimzoCenter() + direction * (55.0 / length);
    }

    int hitAxis(QpointF mouse) const
    {
        int closest = -1;
        double best = 10.0;

        for (int i = 0; i < 3; ++i)
        {
            const QPointF line = axisTip(i) - gizmoCenter();
            const double  t = std::clamp (OPointF::dotProduct(mosue - gizmoCenter() + t * line) / QPointF::dotProduct(line, line), 0.18, 1.0);

            const
        }
    }
};