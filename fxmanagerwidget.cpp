#include "fxmanagerwidget.h"
#include <QJsonArray>
#include <QMouseEvent>
#include <QVBoxLayout>
#include <QJsonDocument>
#include "globalfx.h"

/// @brief Constructs a new FXManagerWidget instance.
///
/// This constructor initializes the FX manager widget with the specified parent widget.
/// It sets up the basic UI structure and connects necessary signals and slots.
///
/// @param parent The parent widget of this widget, or nullptr if no parent.
FXManagerWidget::FXManagerWidget(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(200, 100);
    auto *windowLayout = new QHBoxLayout(this);
    auto *centerLayout = new QVBoxLayout(this);

    auto *leftContainer = new QWidget;
    leftContainer->setMaximumWidth(300);
    auto *listLayout = new QVBoxLayout(leftContainer);
    //listLayout->addWidget(m_addFXButton);
    //connect(m_addFXButton, &QPushButton::clicked, this, &FXManagerWidget::addFX);
    m_fxList = new QListWidget;
    m_fxList->setMinimumWidth(100);
    auto *localFxLabel = new QLabel("Local FX");
    listLayout->addWidget(localFxLabel);
    m_localFxSearch = new QLineEdit();
    listLayout->addWidget(m_localFxSearch);
    connect(m_localFxSearch, &QLineEdit::textChanged, this, &FXManagerWidget::OnSearchLocal);
    listLayout->addWidget(m_fxList);

    windowLayout->addWidget(leftContainer);
    windowLayout->addLayout(centerLayout);

    QWidget *w = new QWidget;
    auto *form = new QFormLayout(w);
    //form->set
    w->setMaximumHeight(150);
    centerLayout->addWidget(w);
    m_saveButton = new QPushButton("Save");
    m_saveButton->setMinimumWidth(100);
    centerLayout->addWidget(m_saveButton);
    connect(m_saveButton, &QPushButton::clicked, this, &FXManagerWidget::Save);

    auto *fileLayout = new QHBoxLayout;
    selected = new QLabel;
    selected->setText(tr("nothing selected"));
    fileLayout->addWidget(selected);
    fileDialogButton = new QPushButton(tr("Choose..."));
    fileLayout->addWidget(fileDialogButton);

    fxType = new QComboBox;
    fxType->addItem(tr("Local"), QVariant::fromValue(FX::Type::local));
    fxType->addItem(tr("Global"), QVariant::fromValue(FX::Type::global));
    fileLayout->addWidget(fxType);
    form->addRow(fileLayout);
    /*
    azimuth = new QSlider(Qt::Horizontal);
    azimuth->setRange(-180, 180);
    form->addRow(tr("Azimuth (-180 - 180 degree):"), azimuth);

    elevation = new QSlider(Qt::Horizontal);
    elevation->setRange(-90, 90);
    form->addRow(tr("Elevation (-90 - 90 degree)"), elevation);

    distance = new QSlider(Qt::Horizontal);
    distance->setRange(0, 1000);
    distance->setValue(100);
    form->addRow(tr("Distance (0 - 10 meter):"), distance);

    occlusion = new QSlider(Qt::Horizontal);
    occlusion->setRange(0, 400);
    form->addRow(tr("Occlusion (0 - 4):"), occlusion);
*/
    roomDimension = new QSlider(Qt::Horizontal);
    roomDimension->setRange(0, 10000);
    roomDimension->setValue(1000);
    form->addRow(tr("Room dimension (0 - 100 meter):"), roomDimension);

    reverbGain = new QSlider(Qt::Horizontal);
    reverbGain->setRange(0, 500);
    reverbGain->setValue(0);
    form->addRow(tr("Reverb gain (0-5):"), reverbGain);

    reflectionGain = new QSlider(Qt::Horizontal);
    reflectionGain->setRange(0, 500);
    reflectionGain->setValue(0);
    form->addRow(tr("Reflection gain (0-5):"), reflectionGain);

    mode = new QComboBox;
    mode->addItem(tr("Surround"), QVariant::fromValue(QAudioEngine::Surround));
    mode->addItem(tr("Stereo"), QVariant::fromValue(QAudioEngine::Stereo));
    mode->addItem(tr("Headphone"), QVariant::fromValue(QAudioEngine::Headphone));

    form->addRow(tr("Output mode:"), mode);

    m_map = new Map(&engine);
    centerLayout->addWidget(m_map);

    auto *rightContainer = new QWidget;
    rightContainer->setMaximumWidth(600);
    auto *rightListLayout = new QVBoxLayout(rightContainer);
    auto *globalFxLabel = new QLabel("Global FX");
    rightListLayout->addWidget(globalFxLabel); /*
    m_addFXButton = new QPushButton("Add FX");
    m_addFXButton->setMinimumWidth(100);*/
    //listLayout->addWidget(m_addFXButton);
    //connect(m_addFXButton, &QPushButton::clicked, this, &FXManagerWidget::addFX);
    m_globalFXList = new QListWidget;
    m_globalFXList->setMinimumWidth(100);

    m_globalFxSearch = new QLineEdit();
    rightListLayout->addWidget(m_globalFxSearch);
    connect(m_globalFxSearch, &QLineEdit::textChanged, this, &FXManagerWidget::OnSearchGlobal);

    rightListLayout->addWidget(m_globalFXList);

    windowLayout->addWidget(rightContainer);

    /*
    animateButton = new QCheckBox(tr("Animate sound position"));
    form->addRow(animateButton);
*/
    //connect(fileEdit, &QLineEdit::textChanged, this, &FXManagerWidget::fileChanged);
    connect(fileDialogButton, &QPushButton::clicked, this, &FXManagerWidget::openFileDialog);
    /*
    connect(azimuth, &QSlider::valueChanged, this, &AudioWidget::updatePosition);
    connect(elevation, &QSlider::valueChanged, this, &AudioWidget::updatePosition);
    connect(distance, &QSlider::valueChanged, this, &AudioWidget::updatePosition);
    connect(occlusion, &QSlider::valueChanged, this, &AudioWidget::newOcclusion);
*/
    connect(roomDimension, &QSlider::valueChanged, this, &FXManagerWidget::updateRoom);
    connect(reverbGain, &QSlider::valueChanged, this, &FXManagerWidget::updateRoom);
    connect(reflectionGain, &QSlider::valueChanged, this, &FXManagerWidget::updateRoom);

    connect(mode, &QComboBox::currentIndexChanged, this, &FXManagerWidget::modeChanged);

    room = new QAudioRoom(&engine);
    room->setWallMaterial(QAudioRoom::BackWall, QAudioRoom::BrickBare);
    room->setWallMaterial(QAudioRoom::FrontWall, QAudioRoom::BrickBare);
    room->setWallMaterial(QAudioRoom::LeftWall, QAudioRoom::BrickBare);
    room->setWallMaterial(QAudioRoom::RightWall, QAudioRoom::BrickBare);
    room->setWallMaterial(QAudioRoom::Floor, QAudioRoom::Marble);
    room->setWallMaterial(QAudioRoom::Ceiling, QAudioRoom::WoodCeiling);
    updateRoom();

    listener = new QAudioListener(&engine);
    listener->setPosition({});
    listener->setRotation({});
    engine.start();

    sound = new QSpatialSound(&engine);

    //QAmbientSound *aSound = new QAmbientSound(&engine);
    //aSound->setSource({"/home/spacedviking/Musik/Main Title1.mp3"});
    //aSound->setVolume(1);
    //aSound->play();
    //updatePosition();

    animation = new QPropertyAnimation(azimuth, "value");
    animation->setDuration(10000);
    animation->setStartValue(-180);
    animation->setEndValue(180);
    animation->setLoopCount(-1);
    connect(animateButton, &QCheckBox::toggled, this, &FXManagerWidget::animateChanged);
    Load();
}

void FXManagerWidget::updatePosition()
{
    /*const float az = azimuth->value() / 180. * M_PI;
    const float el = elevation->value() / 180. * M_PI;
    const float d = distance->value();

    const float x = d * sin(az) * cos(el);
    const float y = d * sin(el);
    const float z = -d * cos(az) * cos(el);
    sound->setPosition({x, y, z});*/
}

FXManagerWidget::~FXManagerWidget()
{
    for (FX *fx : std::as_const(m_fx)) {
        if (fx) {
            delete fx;
        }
    }
}

void FXManagerWidget::SetSelectedFX()
{
    m_selectedFX = (FX *) sender();
    m_map->setCurrentFX(m_selectedFX);
    if (!m_selectedFX) {
        selected->setText("nothing selected");
    } else {
        selected->setText(m_selectedFX->audioFX().toDisplayString());
    }
    selected->setText(m_selectedFX->audioFX().toDisplayString());
}

void FXManagerWidget::SetSelectedFXS(FX *fx)
{
    m_selectedFX = fx;
    m_map->setCurrentFX(m_selectedFX);
    if (!m_selectedFX) {
        selected->setText("nothing selected");
    } else {
        selected->setText(m_selectedFX->audioFX().fileName());
    }
}

void FXManagerWidget::Save()
{
    QJsonObject file;
    QJsonArray localFX;
    QJsonArray globalFX;
    for (auto *fx : m_fx) {
        if (fx->type() == FX::local) {
            localFX.append(fx->Save());
        } else {
            globalFX.append(fx->Save());
        }
    }
    file.insert("LocalFX", localFX);
    file.insert("GlobalFX", globalFX);

    // TODO saving to file
    QString base = QCoreApplication::applicationDirPath();
    QString full = QDir::cleanPath(base + "/" + SAVE_PATH);

    QFileInfo info(full);
    QDir dir;
    dir.mkpath(info.path()); // erstellt alle fehlenden Ordner
    QJsonDocument doc(file);

    QFile outFile(full);
    if (!outFile.open(QIODevice::ReadWrite)) {
        return;
    } else {
        qDebug() << "JSONTest2 File open!";
    }
    outFile.write(doc.toJson());
    outFile.close();
}

void FXManagerWidget::Load()
{
    QByteArray val;

    QString base = QCoreApplication::applicationDirPath();
    QString full = QDir::cleanPath(base + "/" + SAVE_PATH);
    QFile file(full);
    if (!file.open(QIODevice::ReadOnly)) {
        return;
    } else {
        qDebug() << "JSONTest2 File open!";
    }
    val = file.readAll();
    file.close();
    QJsonDocument doc = QJsonDocument::fromJson(val);
    QJsonObject obj = doc.object();
    QJsonArray localFX = obj.value("LocalFX").toArray();
    for (int i = 0; i < localFX.size(); ++i) {
        QJsonObject localObj = localFX[i].toObject();
        addFX(&localObj, FX::local);
    }
    QJsonArray globalFX = obj.value("GlobalFX").toArray();
    for (int i = 0; i < globalFX.size(); ++i) {
        QJsonObject globalObj = globalFX[i].toObject();
        addFX(&globalObj, FX::global);
    }
}

void FXManagerWidget::addFX(QJsonObject *obj, FX::Type type)
{
    //std::cout << "Add FX" << type << "\n";
    m_fx.push_back(type == FX::Type::local ? new FX(nullptr) : new GlobalFX(&engine));

    m_fx.back()->setAudioFX(obj->value("AudioFX").toString());
    m_fx.back()->setLoop(obj->value("Loop").toBool());
    m_fx.back()->setVolume(obj->value("Volume").toDouble());
    m_fx.back()->setOcclusion(obj->value("Occlusion").toDouble());

    QListWidgetItem *item = new QListWidgetItem(m_fx.back()->name());
    item->setTextAlignment(Qt::AlignTop);
    item->setSizeHint({0, 150});
    if (type == FX::Type::global) {
        m_globalFXList->addItem(item);
        m_globalFXList->setItemWidget(item, m_fx.back());
        return;
    }

    m_fxList->addItem(item);
    m_fxList->setItemWidget(item, m_fx.back());
    connect(m_fx.back(), &FX::selected, this, &FXManagerWidget::SetSelectedFX);
}

void FXManagerWidget::OnSearchLocal(const QString &search)
{
    QList<QListWidgetItem *> list = m_fxList->findItems(search, Qt::MatchContains);
    for (int i = 0; i < m_fxList->count(); i++) {
        m_fxList->item(i)->setHidden(true);
    }
    for (QListWidgetItem *item : list) {
        item->setHidden(false);
    }
}

void FXManagerWidget::OnSearchGlobal(const QString &search)
{
    QList<QListWidgetItem *> list = m_globalFXList->findItems(search, Qt::MatchContains);
    for (int i = 0; i < m_globalFXList->count(); i++) {
        m_globalFXList->item(i)->setHidden(true);
    }
    for (QListWidgetItem *item : list) {
        item->setHidden(false);
    }
}

void FXManagerWidget::addFX(QUrl url, FX::Type type)
{
    //std::cout << "Add FX" << type << "\n";
    m_fx.push_back(type == FX::Type::local ? new FX(nullptr) : new GlobalFX(&engine));
    m_fx.back()->setAudioFX(url);
    QListWidgetItem *item = new QListWidgetItem(m_fx.back()->name());
    item->setTextAlignment(Qt::AlignTop);
    item->setSizeHint({0, 150});

    if (type == FX::Type::global) {
        m_globalFXList->addItem(item);
        m_globalFXList->setItemWidget(item, m_fx.back());
        return;
    }

    m_fxList->addItem(item);
    m_fxList->setItemWidget(item, m_fx.back());
    connect(m_fx.back(), &FX::selected, this, &FXManagerWidget::SetSelectedFX);
}

void FXManagerWidget::newOcclusion()
{
    sound->setOcclusionIntensity(occlusion->value() / 100.);
}

void FXManagerWidget::modeChanged()
{
    engine.setOutputMode(mode->currentData().value<QAudioEngine::OutputMode>());
}

void FXManagerWidget::fileChanged(const QString &file)
{
    sound->setSource(QUrl::fromLocalFile(file));
    sound->setSize(5);
    sound->setLoops(QSpatialSound::Infinite);
}

void FXManagerWidget::openFileDialog()
{
    if (fileDialog == nullptr) {
        const QString dir = QStandardPaths::writableLocation(QStandardPaths::MusicLocation);
        fileDialog = new QFileDialog(this, tr("Open Audio File"), dir);
        fileDialog->setAcceptMode(QFileDialog::AcceptOpen);
        const QStringList mimeTypes{
            "audio/x-wav",
            "audio/mpeg",
            "audio/aac",
            "audio/x-ms-wma",
            "audio/x-flac+ogg",
        };
        fileDialog->setMimeTypeFilters(mimeTypes);
        fileDialog->selectMimeTypeFilter(mimeTypes.constFirst());
    }

    if (fileDialog->exec() == QDialog::Accepted) { // todo
        //fileEdit->setText(fileDialog->selectedFiles().constFirst());
        //selected->setText(fileDialog->selectedFiles().constFirst());
        addFX(fileDialog->selectedFiles().constFirst(), fxType->currentData().value<FX::Type>());
        if (fxType->currentData().value<FX::Type>() == FX::Type::local) {
            SetSelectedFXS(m_fx.back());
        }
    }
}

void FXManagerWidget::updateRoom()
{
    const float d = roomDimension->value();
    room->setDimensions(QVector3D(d, d, d));
    room->setReflectionGain(float(reflectionGain->value()) / 100);
    room->setReverbGain(float(reverbGain->value()) / 100);
    m_map->setRoomSize(d);
}

void FXManagerWidget::animateChanged()
{
    if (animateButton->isChecked())
        animation->start();
    else
        animation->stop();
}
