#ifndef AUDIOWIDGET_H
#define AUDIOWIDGET_H

// Copyright (C) 2022 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

#include "fx.h"
#include "map.h"
#include <QApplication>
#include <QAudioEngine>
#include <QAudioListener>
#include <QAudioRoom>
#include <QCheckBox>
#include <QComboBox>
#include <QCommandLineParser>
#include <QFileDialog>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLibraryInfo>
#include <QLineEdit>
#include <QListWidget>
#include <QPropertyAnimation>
#include <QPushButton>
#include <QSlider>
#include <QSpatialSound>
#include <QStandardPaths>

#define SAVE_PATH "Saves/save.json"

/// @class AudioWidget
/// @brief A widget for managing audio playback and spatial sound effects.
/// 
/// The AudioWidget class provides a user interface for controlling various
/// audio-related features such as spatial sound, room acoustics, and audio
/// engine settings. It allows users to load audio files, adjust volume,
/// enable/disable spatial sound, and configure audio listener properties.
///
/// This class integrates with Qt's audio engine to provide immersive audio
/// experiences with 3D positional audio support.
///
/// @sa QAudioEngine, QSpatialSound, QAudioListener, QAudioRoom
class FXManagerWidget : public QWidget {
public:
  FXManagerWidget(QWidget *parent);
  void setFile(const QString &file);

  ~FXManagerWidget();

  void SetSelectedFX();
  void SetSelectedFXS(FX *fx);

  void Save(); // TODO
  void Load();

  void addFX(QJsonObject *obj, FX::Type type = FX::Type::local);

  void OnSearchLocal(const QString &search);
  void OnSearchGlobal(const QString &search);
public slots:
  void addFX(QUrl url = QUrl(""), FX::Type type = FX::Type::local);

private slots:
  void updatePosition();
  void newOcclusion();
  void modeChanged();
  void fileChanged(const QString &file);
  void openFileDialog();
  void updateRoom();
  void animateChanged();

private:
  QLabel *selected = nullptr;
  QPushButton *fileDialogButton = nullptr;
  QSlider *azimuth = nullptr;
  QSlider *elevation = nullptr;
  QSlider *distance = nullptr;
  QSlider *occlusion = nullptr;
  QSlider *roomDimension = nullptr;
  QSlider *reverbGain = nullptr;
  QSlider *reflectionGain = nullptr;
  QComboBox *mode = nullptr;
  QCheckBox *animateButton = nullptr;
  QPropertyAnimation *animation = nullptr;

  QComboBox *fxType = nullptr;
  QListWidget *m_fxList;
  QListWidget *m_globalFXList;
  QLineEdit *m_localFxSearch = nullptr;
  QLineEdit *m_globalFxSearch = nullptr;
  QPushButton *m_saveButton = nullptr;

  QAudioEngine engine;
  QAudioListener *listener = nullptr;
  QSpatialSound *sound = nullptr;
  QAudioRoom *room = nullptr;
  QFileDialog *fileDialog = nullptr;

  Map *m_map = nullptr;
  FX *m_selectedFX = nullptr;
  QList<FX *> m_fx{};
  // QList<FX> m_localFx;
};

#endif // AUDIOWIDGET_H
