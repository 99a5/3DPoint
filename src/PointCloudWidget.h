#pragma once

#include "Annotation.h"

#include <QMatrix4x4>
#include <QOpenGLWidget>
#include <QPoint>
#include <QVector>

class PointCloudWidget : public QOpenGLWidget
{
    Q_OBJECT

public:
    explicit PointCloudWidget(QWidget *parent = nullptr);

    void setPoints(QVector<Point3D> points);
    const QVector<Point3D> &points() const { return points_; }

    void setBoxes(QVector<AnnotationBox> boxes);
    QVector<AnnotationBox> boxes() const { return boxes_; }
    void addBox(const AnnotationBox &box);
    void updateSelectedBox(const AnnotationBox &box);
    void deleteSelectedBox();
    void setSelectedBox(int index);
    int selectedBox() const { return selectedBox_; }

signals:
    void selectedBoxChanged(int index);
    void boxesChanged();

protected:
    void paintGL() override;
    void resizeGL(int width, int height) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;

private:
    QPointF project(const QVector3D &point) const;
    QVector<QVector3D> boxCorners(const AnnotationBox &box) const;
    void drawGrid(QPainter &painter) const;
    void drawAxes(QPainter &painter) const;
    void drawBox(QPainter &painter, const AnnotationBox &box, bool selected) const;
    void selectBoxAt(const QPoint &pos);
    QMatrix4x4 viewProjection() const;

    QVector<Point3D> points_;
    QVector<AnnotationBox> boxes_;
    int selectedBox_ = -1;

    float yaw_ = -35.0f;
    float pitch_ = -35.0f;
    float distance_ = 45.0f;
    QVector3D target_ = QVector3D(0.0f, 0.0f, 0.0f);
    QPoint lastMousePos_;
    Qt::MouseButton activeButton_ = Qt::NoButton;
};
