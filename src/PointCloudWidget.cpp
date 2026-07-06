#include "PointCloudWidget.h"

#include <QMouseEvent>
#include <QPainter>
#include <QtMath>

namespace {

float clampFloat(float value, float minValue, float maxValue)
{
    return qMax(minValue, qMin(maxValue, value));
}

} // namespace

PointCloudWidget::PointCloudWidget(QWidget *parent)
    : QOpenGLWidget(parent)
{
    setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);
}

void PointCloudWidget::setPoints(QVector<Point3D> points)
{
    points_ = std::move(points);
    update();
}

void PointCloudWidget::setBoxes(QVector<AnnotationBox> boxes)
{
    boxes_ = std::move(boxes);
    selectedBox_ = boxes_.isEmpty() ? -1 : qMin(selectedBox_, boxes_.size() - 1);
    emit boxesChanged();
    emit selectedBoxChanged(selectedBox_);
    update();
}

void PointCloudWidget::addBox(const AnnotationBox &box)
{
    boxes_.push_back(box);
    selectedBox_ = boxes_.size() - 1;
    emit boxesChanged();
    emit selectedBoxChanged(selectedBox_);
    update();
}

void PointCloudWidget::updateSelectedBox(const AnnotationBox &box)
{
    if (selectedBox_ < 0 || selectedBox_ >= boxes_.size()) {
        return;
    }
    boxes_[selectedBox_] = box;
    emit boxesChanged();
    update();
}

void PointCloudWidget::deleteSelectedBox()
{
    if (selectedBox_ < 0 || selectedBox_ >= boxes_.size()) {
        return;
    }
    boxes_.removeAt(selectedBox_);
    selectedBox_ = boxes_.isEmpty() ? -1 : qMin(selectedBox_, boxes_.size() - 1);
    emit boxesChanged();
    emit selectedBoxChanged(selectedBox_);
    update();
}

void PointCloudWidget::setSelectedBox(int index)
{
    const int nextIndex = (index >= 0 && index < boxes_.size()) ? index : -1;
    if (nextIndex == selectedBox_) {
        return;
    }
    selectedBox_ = nextIndex;
    emit selectedBoxChanged(selectedBox_);
    update();
}

void PointCloudWidget::paintGL()
{
    QPainter painter(this);
    painter.fillRect(rect(), QColor(20, 24, 31));
    painter.setRenderHint(QPainter::Antialiasing, true);

    drawGrid(painter);
    drawAxes(painter);

    painter.setRenderHint(QPainter::Antialiasing, false);
    for (const Point3D &point : points_) {
        const QPointF screen = project(point.position);
        if (!rect().adjusted(-20, -20, 20, 20).contains(screen.toPoint())) {
            continue;
        }
        painter.setPen(point.color);
        painter.drawPoint(screen);
    }

    painter.setRenderHint(QPainter::Antialiasing, true);
    for (int i = 0; i < boxes_.size(); ++i) {
        drawBox(painter, boxes_[i], i == selectedBox_);
    }

    painter.setPen(QColor(210, 220, 235));
    painter.drawText(12, 22, QStringLiteral("Points: %1   Boxes: %2").arg(points_.size()).arg(boxes_.size()));
    painter.drawText(12, 42, QStringLiteral("Left: rotate   Right/Middle: pan   Wheel: zoom   Click box: select"));
}

void PointCloudWidget::resizeGL(int width, int height)
{
    Q_UNUSED(width)
    Q_UNUSED(height)
}

void PointCloudWidget::mousePressEvent(QMouseEvent *event)
{
    lastMousePos_ = event->pos();
    activeButton_ = event->button();
    if (event->button() == Qt::LeftButton) {
        selectBoxAt(event->pos());
    }
}

void PointCloudWidget::mouseMoveEvent(QMouseEvent *event)
{
    const QPoint delta = event->pos() - lastMousePos_;
    lastMousePos_ = event->pos();

    if (activeButton_ == Qt::LeftButton && event->buttons().testFlag(Qt::LeftButton)) {
        yaw_ += delta.x() * 0.35f;
        pitch_ = clampFloat(pitch_ + delta.y() * 0.35f, -85.0f, 85.0f);
        update();
    } else if ((activeButton_ == Qt::RightButton || activeButton_ == Qt::MiddleButton)
               && (event->buttons().testFlag(Qt::RightButton) || event->buttons().testFlag(Qt::MiddleButton))) {
        const float scale = distance_ * 0.0018f;
        target_ += QVector3D(-delta.x() * scale, delta.y() * scale, 0.0f);
        update();
    }
}

void PointCloudWidget::mouseReleaseEvent(QMouseEvent *event)
{
    Q_UNUSED(event)
    activeButton_ = Qt::NoButton;
}

void PointCloudWidget::wheelEvent(QWheelEvent *event)
{
    const float steps = event->angleDelta().y() / 120.0f;
    distance_ *= std::pow(0.88f, steps);
    distance_ = clampFloat(distance_, 5.0f, 250.0f);
    update();
}

QPointF PointCloudWidget::project(const QVector3D &point) const
{
    const QMatrix4x4 vp = viewProjection();
    const QVector4D clip = vp * QVector4D(point, 1.0f);
    if (qFuzzyIsNull(clip.w())) {
        return QPointF(-100000.0, -100000.0);
    }
    const QVector3D ndc = clip.toVector3DAffine();
    return QPointF((ndc.x() * 0.5f + 0.5f) * width(),
                   (1.0f - (ndc.y() * 0.5f + 0.5f)) * height());
}

QVector<QVector3D> PointCloudWidget::boxCorners(const AnnotationBox &box) const
{
    const float lx = box.size.x() * 0.5f;
    const float wy = box.size.y() * 0.5f;
    const float hz = box.size.z() * 0.5f;
    const float yaw = qDegreesToRadians(box.yawDegrees);
    const float c = qCos(yaw);
    const float s = qSin(yaw);

    QVector<QVector3D> corners;
    corners.reserve(8);
    for (float z : {-hz, hz}) {
        for (float y : {-wy, wy}) {
            for (float x : {-lx, lx}) {
                QVector3D local(x, y, z);
                QVector3D rotated(local.x() * c - local.y() * s,
                                  local.x() * s + local.y() * c,
                                  local.z());
                corners.push_back(box.center + rotated);
            }
        }
    }
    return corners;
}

void PointCloudWidget::drawGrid(QPainter &painter) const
{
    painter.setPen(QPen(QColor(55, 62, 76), 1));
    for (int i = -30; i <= 30; i += 2) {
        painter.drawLine(project(QVector3D(i, -30, 0)), project(QVector3D(i, 30, 0)));
        painter.drawLine(project(QVector3D(-30, i, 0)), project(QVector3D(30, i, 0)));
    }
}

void PointCloudWidget::drawAxes(QPainter &painter) const
{
    painter.setPen(QPen(QColor(255, 85, 85), 2));
    painter.drawLine(project(QVector3D(0, 0, 0)), project(QVector3D(5, 0, 0)));
    painter.drawText(project(QVector3D(5.5f, 0, 0)), QStringLiteral("X"));

    painter.setPen(QPen(QColor(85, 220, 120), 2));
    painter.drawLine(project(QVector3D(0, 0, 0)), project(QVector3D(0, 5, 0)));
    painter.drawText(project(QVector3D(0, 5.5f, 0)), QStringLiteral("Y"));

    painter.setPen(QPen(QColor(90, 150, 255), 2));
    painter.drawLine(project(QVector3D(0, 0, 0)), project(QVector3D(0, 0, 3)));
    painter.drawText(project(QVector3D(0, 0, 3.5f)), QStringLiteral("Z"));
}

void PointCloudWidget::drawBox(QPainter &painter, const AnnotationBox &box, bool selected) const
{
    const QVector<QVector3D> corners = boxCorners(box);
    const int edges[12][2] = {
        {0, 1}, {0, 2}, {1, 3}, {2, 3},
        {4, 5}, {4, 6}, {5, 7}, {6, 7},
        {0, 4}, {1, 5}, {2, 6}, {3, 7}
    };

    QColor color = selected ? QColor(255, 245, 120) : box.color;
    painter.setPen(QPen(color, selected ? 3 : 2));
    for (const auto &edge : edges) {
        painter.drawLine(project(corners[edge[0]]), project(corners[edge[1]]));
    }
    painter.drawText(project(box.center + QVector3D(0.0f, 0.0f, box.size.z() * 0.65f)), box.label);
}

void PointCloudWidget::selectBoxAt(const QPoint &pos)
{
    int bestIndex = -1;
    qreal bestDistance = 18.0;

    for (int i = 0; i < boxes_.size(); ++i) {
        const QPointF center = project(boxes_[i].center);
        const qreal distance = QLineF(pos, center).length();
        if (distance < bestDistance) {
            bestDistance = distance;
            bestIndex = i;
        }
    }

    if (bestIndex != selectedBox_) {
        selectedBox_ = bestIndex;
        emit selectedBoxChanged(selectedBox_);
        update();
    }
}

QMatrix4x4 PointCloudWidget::viewProjection() const
{
    QMatrix4x4 projection;
    projection.perspective(45.0f, qMax(1.0f, width() * 1.0f) / qMax(1.0f, height() * 1.0f), 0.1f, 1000.0f);

    const float yaw = qDegreesToRadians(yaw_);
    const float pitch = qDegreesToRadians(pitch_);
    const QVector3D eye(
        target_.x() + distance_ * qCos(pitch) * qCos(yaw),
        target_.y() + distance_ * qCos(pitch) * qSin(yaw),
        target_.z() + distance_ * qSin(pitch));

    QMatrix4x4 view;
    view.lookAt(eye, target_, QVector3D(0.0f, 0.0f, 1.0f));
    return projection * view;
}
