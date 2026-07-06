#pragma once

#include "Annotation.h"
#include "PointCloudWidget.h"

#include <QDoubleSpinBox>
#include <QLineEdit>
#include <QListWidget>
#include <QMainWindow>
#include <QVector>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    void createActions();
    void createInspector();
    void refreshBoxList();
    void loadPointCloud();
    void generateSampleCloud();
    void addBox();
    void deleteBox();
    void saveLabels();
    void loadLabels();
    void selectBox(int index);
    void updateEditorFromSelection();
    void applyEditorToSelection();

    static QVector<Point3D> readPointCloudFile(const QString &fileName);
    static QVector<Point3D> makeSampleCloud();

    PointCloudWidget *viewer_ = nullptr;
    QListWidget *boxList_ = nullptr;
    QLineEdit *labelEdit_ = nullptr;
    QDoubleSpinBox *cxSpin_ = nullptr;
    QDoubleSpinBox *cySpin_ = nullptr;
    QDoubleSpinBox *czSpin_ = nullptr;
    QDoubleSpinBox *lengthSpin_ = nullptr;
    QDoubleSpinBox *widthSpin_ = nullptr;
    QDoubleSpinBox *heightSpin_ = nullptr;
    QDoubleSpinBox *yawSpin_ = nullptr;
    bool updatingEditor_ = false;
};
