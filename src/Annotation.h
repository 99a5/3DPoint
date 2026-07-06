#pragma once

#include <QColor>
#include <QJsonObject>
#include <QVector3D>

struct Point3D
{
    QVector3D position;
    QColor color;
};

struct AnnotationBox
{
    QString label = QStringLiteral("car");
    QVector3D center = QVector3D(0.0f, 0.0f, 0.0f);
    QVector3D size = QVector3D(4.0f, 1.8f, 1.6f);
    float yawDegrees = 0.0f;
    QColor color = QColor(255, 170, 0);

    QJsonObject toJson() const
    {
        QJsonObject obj;
        obj["label"] = label;
        obj["cx"] = center.x();
        obj["cy"] = center.y();
        obj["cz"] = center.z();
        obj["length"] = size.x();
        obj["width"] = size.y();
        obj["height"] = size.z();
        obj["yaw_degrees"] = yawDegrees;
        obj["color"] = color.name();
        return obj;
    }

    static AnnotationBox fromJson(const QJsonObject &obj)
    {
        AnnotationBox box;
        box.label = obj.value("label").toString(QStringLiteral("car"));
        box.center = QVector3D(
            static_cast<float>(obj.value("cx").toDouble()),
            static_cast<float>(obj.value("cy").toDouble()),
            static_cast<float>(obj.value("cz").toDouble()));
        box.size = QVector3D(
            static_cast<float>(obj.value("length").toDouble(4.0)),
            static_cast<float>(obj.value("width").toDouble(1.8)),
            static_cast<float>(obj.value("height").toDouble(1.6)));
        box.yawDegrees = static_cast<float>(obj.value("yaw_degrees").toDouble());
        box.color = QColor(obj.value("color").toString(QStringLiteral("#ffaa00")));
        if (!box.color.isValid()) {
            box.color = QColor(255, 170, 0);
        }
        return box;
    }
};
