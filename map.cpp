#include "map.h"
#include <QMouseEvent>
#include <QPaintEvent>
#include <QPainter>
#include <QSpatialSound>

Map::Map(QAudioEngine *engine, QWidget *parent)
    : QWidget{parent}
{
    m_engine = engine;
    setAutoFillBackground(true);
    setStyleSheet("background-color: blue;");
}

void Map::setCurrentFX(FX *fx)
{
    m_currentFX = fx;
}

void Map::mousePressEvent(QMouseEvent *event)
{
    if (!m_engine) {
        return;
    }
    if (!m_currentFX) {
        return;
    }
    if (!m_currentFX->audioFX().isValid()) {
        return;
    }
    if (!(event->button() & Qt::LeftButton)) {
        return;
    }

    QSpatialSound *sound = new QSpatialSound(m_engine);

    sound->setPosition({(((float) event->position().x() - (width() / 2)) / (float) height()
                         * m_roomSize) /*+ 100*/,
                        0,
                        (((float) event->position().y() - (height() / 2)) / (float) height()
                         * m_roomSize) /*+ 100*/});

    sound->setSource(m_currentFX->audioFX());
    sound->setVolume(m_currentFX->volume());
    sound->setOcclusionIntensity(m_currentFX->occlusion());
    sound->setLoops(m_currentFX->loop() ? QSpatialSound::Loops::Infinite
                                        : QSpatialSound::Loops::Once);
    sound->play();
    QPointF point = {(float) event->position().x() - (width() / 2),
                     (float) event->position().y() - (height() / 2)};
    qDebug() << point << "\n";
}

void Map::paintEvent(QPaintEvent *event)
{
    // 1. Den Painter initialisieren und ihm das Event übergeben (Der notwendige Paint Device).
    QPainter painter(this);

    // 2. *** HIER DER WICHTIGE SCHRITT: DEN HINTERGRUNDZEICHNEN ***

    QRect myrect;
    QPoint center;
    int fullRadius;
    if (width() > height()) {
        center = {((width() - height()) / 2) + (height() / 2), height() / 2};
        fullRadius = height() / 2;
    } else {
        center = {width() / 2, ((height() - width()) / 2) + (width() / 2)};
        fullRadius = width() / 2;
    }
    painter.setBrush(Qt::lightGray);
    painter.drawEllipse(center, fullRadius, fullRadius);

    int lines = floor(roomSize() / 500); // ring every 5m
    if (lines != 0) {
        int space = fullRadius / lines;
        /*
        QPen pen;
        pen.setColor(Qt::black);
        painter.setPen(pen);*/
        painter.setPen(QPen(Qt::black, 2));
        painter.setBrush(Qt::black);
        painter.setBrush(Qt::NoBrush);
        for (int i = 1; i < lines; ++i) {
            painter.drawEllipse(center, space * i, space * i);
        }
    }
    // 3. Die Standard-Qt-Zeichnung aufrufen! (EXTREM WICHTIG!)
    // Wir rufen die Basisklasse auf, damit Widgets wie Buttons oder Labels
    // *über* unseren blauen Hintergrund korrekt gezeichnet werden können.
    QWidget::paintEvent(event);
}

float Map::roomSize() const
{
    return m_roomSize;
}

void Map::setRoomSize(float newRoomSize)
{
    if (qFuzzyCompare(m_roomSize, newRoomSize))
        return;
    m_roomSize = newRoomSize;
    QWidget::repaint();
    emit roomSizeChanged();
}
