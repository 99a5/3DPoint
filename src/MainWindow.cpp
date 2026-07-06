#include "MainWindow.h"

#include <QAction>
#include <QDockWidget>
#include <QFile>
#include <QFileDialog>
#include <QFormLayout>
#include <QJsonArray>
#include <QJsonDocument>
#include <QMessageBox>
#include <QRandomGenerator>
#include <QRegExp>
#include <QStatusBar>
#include <QTextStream>
#include <QToolBar>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    viewer_ = new PointCloudWidget(this);
    setCentralWidget(viewer_);
    resize(1280, 780);
    setWindowTitle(QStringLiteral("3D Point Cloud Label Demo"));

    createActions();
    createInspector();
    generateSampleCloud();

    connect(viewer_, &PointCloudWidget::boxesChanged, this, &MainWindow::refreshBoxList);
    connect(viewer_, &PointCloudWidget::selectedBoxChanged, this, &MainWindow::selectBox);
}

void MainWindow::createActions()
{
    QToolBar *toolbar = addToolBar(QStringLiteral("Tools"));
    toolbar->setMovable(false);

    QAction *openCloudAction = toolbar->addAction(QStringLiteral("Open Cloud"));
    connect(openCloudAction, &QAction::triggered, this, &MainWindow::loadPointCloud);

    QAction *sampleAction = toolbar->addAction(QStringLiteral("Sample Cloud"));
    connect(sampleAction, &QAction::triggered, this, &MainWindow::generateSampleCloud);

    toolbar->addSeparator();

    QAction *addBoxAction = toolbar->addAction(QStringLiteral("Add Box"));
    connect(addBoxAction, &QAction::triggered, this, &MainWindow::addBox);

    QAction *deleteBoxAction = toolbar->addAction(QStringLiteral("Delete Box"));
    connect(deleteBoxAction, &QAction::triggered, this, &MainWindow::deleteBox);

    toolbar->addSeparator();

    QAction *saveLabelsAction = toolbar->addAction(QStringLiteral("Save Labels"));
    connect(saveLabelsAction, &QAction::triggered, this, &MainWindow::saveLabels);

    QAction *loadLabelsAction = toolbar->addAction(QStringLiteral("Load Labels"));
    connect(loadLabelsAction, &QAction::triggered, this, &MainWindow::loadLabels);
}

void MainWindow::createInspector()
{
    QDockWidget *dock = new QDockWidget(QStringLiteral("Annotations"), this);
    QWidget *panel = new QWidget(dock);
    QVBoxLayout *root = new QVBoxLayout(panel);

    boxList_ = new QListWidget(panel);
    root->addWidget(boxList_);
    connect(boxList_, &QListWidget::currentRowChanged, viewer_, [this](int row) {
        viewer_->setSelectedBox(row);
    });

    QFormLayout *form = new QFormLayout();
    root->addLayout(form);

    labelEdit_ = new QLineEdit(panel);
    form->addRow(QStringLiteral("Label"), labelEdit_);

    auto makeSpin = [panel](double minValue, double maxValue, double step) {
        QDoubleSpinBox *spin = new QDoubleSpinBox(panel);
        spin->setRange(minValue, maxValue);
        spin->setSingleStep(step);
        spin->setDecimals(3);
        return spin;
    };

    cxSpin_ = makeSpin(-1000.0, 1000.0, 0.1);
    cySpin_ = makeSpin(-1000.0, 1000.0, 0.1);
    czSpin_ = makeSpin(-1000.0, 1000.0, 0.1);
    lengthSpin_ = makeSpin(0.05, 100.0, 0.1);
    widthSpin_ = makeSpin(0.05, 100.0, 0.1);
    heightSpin_ = makeSpin(0.05, 100.0, 0.1);
    yawSpin_ = makeSpin(-180.0, 180.0, 1.0);

    form->addRow(QStringLiteral("Center X"), cxSpin_);
    form->addRow(QStringLiteral("Center Y"), cySpin_);
    form->addRow(QStringLiteral("Center Z"), czSpin_);
    form->addRow(QStringLiteral("Length"), lengthSpin_);
    form->addRow(QStringLiteral("Width"), widthSpin_);
    form->addRow(QStringLiteral("Height"), heightSpin_);
    form->addRow(QStringLiteral("Yaw"), yawSpin_);

    const QList<QDoubleSpinBox *> spins = {cxSpin_, cySpin_, czSpin_, lengthSpin_, widthSpin_, heightSpin_, yawSpin_};
    for (QDoubleSpinBox *spin : spins) {
        connect(spin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MainWindow::applyEditorToSelection);
    }
    connect(labelEdit_, &QLineEdit::editingFinished, this, &MainWindow::applyEditorToSelection);

    dock->setWidget(panel);
    addDockWidget(Qt::RightDockWidgetArea, dock);
}

void MainWindow::refreshBoxList()
{
    const int selected = viewer_->selectedBox();
    boxList_->blockSignals(true);
    boxList_->clear();
    const QVector<AnnotationBox> boxes = viewer_->boxes();
    for (int i = 0; i < boxes.size(); ++i) {
        boxList_->addItem(QStringLiteral("%1  #%2").arg(boxes[i].label).arg(i));
    }
    boxList_->setCurrentRow(selected);
    boxList_->blockSignals(false);
    updateEditorFromSelection();
}

void MainWindow::loadPointCloud()
{
    const QString fileName = QFileDialog::getOpenFileName(
        this,
        QStringLiteral("Open point cloud"),
        QString(),
        QStringLiteral("Point cloud (*.txt *.xyz *.pcd);;All files (*.*)"));
    if (fileName.isEmpty()) {
        return;
    }

    QVector<Point3D> points = readPointCloudFile(fileName);
    if (points.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("Open failed"), QStringLiteral("No valid point rows found."));
        return;
    }
    viewer_->setPoints(points);
    statusBar()->showMessage(QStringLiteral("Loaded %1 points").arg(points.size()), 3000);
}

void MainWindow::generateSampleCloud()
{
    viewer_->setPoints(makeSampleCloud());
    viewer_->setBoxes({});

    AnnotationBox car;
    car.label = QStringLiteral("car");
    car.center = QVector3D(6.0f, -1.8f, 0.8f);
    car.size = QVector3D(4.2f, 1.9f, 1.6f);
    viewer_->addBox(car);

    AnnotationBox lane;
    lane.label = QStringLiteral("lane_area");
    lane.center = QVector3D(0.0f, 0.0f, 0.03f);
    lane.size = QVector3D(18.0f, 3.5f, 0.08f);
    lane.color = QColor(80, 200, 255);
    viewer_->addBox(lane);
}

void MainWindow::addBox()
{
    AnnotationBox box;
    box.center = QVector3D(0.0f, 0.0f, 0.8f);
    viewer_->addBox(box);
}

void MainWindow::deleteBox()
{
    viewer_->deleteSelectedBox();
}

void MainWindow::saveLabels()
{
    const QString fileName = QFileDialog::getSaveFileName(
        this,
        QStringLiteral("Save labels"),
        QStringLiteral("labels.json"),
        QStringLiteral("JSON (*.json)"));
    if (fileName.isEmpty()) {
        return;
    }

    QJsonArray annotations;
    for (const AnnotationBox &box : viewer_->boxes()) {
        annotations.append(box.toJson());
    }

    QJsonObject root;
    root["format"] = QStringLiteral("PointCloudLabelDemo");
    root["version"] = 1;
    root["annotations"] = annotations;

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::warning(this, QStringLiteral("Save failed"), file.errorString());
        return;
    }
    file.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
    statusBar()->showMessage(QStringLiteral("Saved labels: %1").arg(fileName), 3000);
}

void MainWindow::loadLabels()
{
    const QString fileName = QFileDialog::getOpenFileName(
        this,
        QStringLiteral("Load labels"),
        QString(),
        QStringLiteral("JSON (*.json)"));
    if (fileName.isEmpty()) {
        return;
    }

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, QStringLiteral("Load failed"), file.errorString());
        return;
    }

    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    const QJsonArray array = doc.object().value("annotations").toArray();
    QVector<AnnotationBox> boxes;
    boxes.reserve(array.size());
    for (const QJsonValue &value : array) {
        if (value.isObject()) {
            boxes.push_back(AnnotationBox::fromJson(value.toObject()));
        }
    }
    viewer_->setBoxes(boxes);
    statusBar()->showMessage(QStringLiteral("Loaded %1 labels").arg(boxes.size()), 3000);
}

void MainWindow::selectBox(int index)
{
    boxList_->blockSignals(true);
    boxList_->setCurrentRow(index);
    boxList_->blockSignals(false);
    updateEditorFromSelection();
}

void MainWindow::updateEditorFromSelection()
{
    const QVector<AnnotationBox> boxes = viewer_->boxes();
    const int index = viewer_->selectedBox();
    const bool enabled = index >= 0 && index < boxes.size();

    updatingEditor_ = true;
    labelEdit_->setEnabled(enabled);
    cxSpin_->setEnabled(enabled);
    cySpin_->setEnabled(enabled);
    czSpin_->setEnabled(enabled);
    lengthSpin_->setEnabled(enabled);
    widthSpin_->setEnabled(enabled);
    heightSpin_->setEnabled(enabled);
    yawSpin_->setEnabled(enabled);

    if (enabled) {
        const AnnotationBox &box = boxes[index];
        labelEdit_->setText(box.label);
        cxSpin_->setValue(box.center.x());
        cySpin_->setValue(box.center.y());
        czSpin_->setValue(box.center.z());
        lengthSpin_->setValue(box.size.x());
        widthSpin_->setValue(box.size.y());
        heightSpin_->setValue(box.size.z());
        yawSpin_->setValue(box.yawDegrees);
    } else {
        labelEdit_->clear();
    }
    updatingEditor_ = false;
}

void MainWindow::applyEditorToSelection()
{
    if (updatingEditor_) {
        return;
    }

    const QVector<AnnotationBox> boxes = viewer_->boxes();
    const int index = viewer_->selectedBox();
    if (index < 0 || index >= boxes.size()) {
        return;
    }

    AnnotationBox box = boxes[index];
    box.label = labelEdit_->text().trimmed().isEmpty() ? QStringLiteral("object") : labelEdit_->text().trimmed();
    box.center = QVector3D(static_cast<float>(cxSpin_->value()),
                           static_cast<float>(cySpin_->value()),
                           static_cast<float>(czSpin_->value()));
    box.size = QVector3D(static_cast<float>(lengthSpin_->value()),
                         static_cast<float>(widthSpin_->value()),
                         static_cast<float>(heightSpin_->value()));
    box.yawDegrees = static_cast<float>(yawSpin_->value());
    viewer_->updateSelectedBox(box);
}

QVector<Point3D> MainWindow::readPointCloudFile(const QString &fileName)
{
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return {};
    }

    QVector<Point3D> points;
    QTextStream stream(&file);
    while (!stream.atEnd()) {
        const QString line = stream.readLine().trimmed();
        if (line.isEmpty() || line.startsWith('#') || line.startsWith("VERSION")) {
            continue;
        }

        const QStringList parts = line.split(QRegExp("\\s+|,"), QString::SkipEmptyParts);
        if (parts.size() < 3) {
            continue;
        }

        bool okX = false;
        bool okY = false;
        bool okZ = false;
        const float x = parts[0].toFloat(&okX);
        const float y = parts[1].toFloat(&okY);
        const float z = parts[2].toFloat(&okZ);
        if (!okX || !okY || !okZ) {
            continue;
        }

        QColor color(210, 220, 235);
        if (parts.size() >= 6) {
            bool okR = false;
            bool okG = false;
            bool okB = false;
            float r = parts[3].toFloat(&okR);
            float g = parts[4].toFloat(&okG);
            float b = parts[5].toFloat(&okB);
            if (okR && okG && okB) {
                if (r <= 1.0f && g <= 1.0f && b <= 1.0f) {
                    r *= 255.0f;
                    g *= 255.0f;
                    b *= 255.0f;
                }
                color = QColor(qBound(0, static_cast<int>(r), 255),
                               qBound(0, static_cast<int>(g), 255),
                               qBound(0, static_cast<int>(b), 255));
            }
        }
        points.push_back({QVector3D(x, y, z), color});
    }
    return points;
}

QVector<Point3D> MainWindow::makeSampleCloud()
{
    QVector<Point3D> points;
    points.reserve(9000);
    QRandomGenerator *rng = QRandomGenerator::global();
    auto randRange = [rng](float minValue, float maxValue) {
        return minValue + static_cast<float>(rng->generateDouble()) * (maxValue - minValue);
    };

    for (int i = 0; i < 6500; ++i) {
        const float x = randRange(-25.0f, 25.0f);
        const float y = randRange(-9.0f, 9.0f);
        const float z = randRange(-0.03f, 0.08f);
        const bool lane = qAbs(y - 1.75f) < 0.08f || qAbs(y + 1.75f) < 0.08f || qAbs(y) < 0.05f;
        points.push_back({QVector3D(x, y, z), lane ? QColor(245, 245, 245) : QColor(80, 88, 96)});
    }

    for (int i = 0; i < 1800; ++i) {
        const float x = randRange(4.0f, 8.0f);
        const float y = randRange(-2.7f, -0.9f);
        const float z = randRange(0.05f, 1.55f);
        points.push_back({QVector3D(x, y, z), QColor(255, 180, 70)});
    }

    for (int i = 0; i < 700; ++i) {
        const float x = randRange(-15.0f, 20.0f);
        const float y = randRange(5.0f, 8.5f);
        const float z = randRange(0.1f, 2.4f);
        points.push_back({QVector3D(x, y, z), QColor(80, 180, 120)});
    }

    return points;
}
