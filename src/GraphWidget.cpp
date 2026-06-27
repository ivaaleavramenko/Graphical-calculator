#include "GraphWidget.h"

GraphWidget::GraphWidget(QWidget *parent)
    : QWidget(parent), 
      backgroundColor(Qt::white), 
      currentLineColor(Qt::blue),
      pointSize(3), 
      scale(50.0), 
      offset(0, 0),
      xMin(-10), xMax(10), yMin(-10), yMax(10),
      autoRange(true),
      selectionMode(false)
{
    setMouseTracking(true);
    nearestPoint.color = Qt::transparent;
}


void GraphWidget::plotFunction(const QString &function, const QColor &color)
{
    QColor plotColor = color.isValid() ? color : currentLineColor;
    
    QVector<QPointF> points;
    QVector<DataPoint> data;
    
    int pointsCount = 1000;
    
    for (int i = 0; i <= pointsCount; ++i) {
        double x = xMin + (xMax - xMin) * i / pointsCount;
        double y = evaluateFunction(x, function);
        
        if (!qIsNaN(y) && !qIsInf(y)) {
            if (y > 1000) y = 1000;
            if (y < -1000) y = -1000;
            points.append(QPointF(x, y));
            data.append({x, y, function});
        }
    }
    
    functionPoints.append(points);
    functionColors.append(plotColor);
    functionExpressions.append(function);
    dataPoints = data;
    
    update();
}


double GraphWidget::evaluateFunction(double x, const QString &function)
{
    if (function.trimmed().isEmpty()) return NAN;
    
    QString expr = function;
    
    expr.replace("^", "**");
    expr.replace("x", QString::number(x, 'g', 10));
    expr.replace("X", QString::number(x, 'g', 10));
    expr.replace(" ", "");
    
    expr.replace("sin", "Math.sin");
    expr.replace("cos", "Math.cos");
    expr.replace("tan", "Math.tan");
    expr.replace("log", "Math.log");
    expr.replace("ln", "Math.log");
    expr.replace("exp", "Math.exp");
    expr.replace("sqrt", "Math.sqrt");
    expr.replace("abs", "Math.abs");
    expr.replace("pi", "3.141592653589793");
    expr.replace("e", "2.718281828459045");
    
    if (expr.contains("!")) {
        return NAN;
    }
    
    QJSEngine engine;
    QJSValue result = engine.evaluate(expr);
    
    if (result.isError()) {
        return NAN;
    }
    
    double value = result.toNumber();
    
    if (qIsNaN(value) || qIsInf(value)) {
        return NAN;
    }
    
    return value;
}


void GraphWidget::clearGraph()
{
    functionPoints.clear();
    functionColors.clear();
    functionExpressions.clear();
    dataPoints.clear();
    annotations.clear();
    selectedPoints.clear();
    nearestPoint.color = Qt::transparent;
    update();
}


void GraphWidget::addAnnotation(const QPointF &pos, const QString &text, const QColor &color)
{
    annotations.append({pos, text, color});
    update();
}

void GraphWidget::loadDataFromFile(const QString &filename)
{
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;
    
    QTextStream in(&file);
    QVector<QPointF> points;
    QVector<DataPoint> data;
    
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty() || line.startsWith("#")) continue;
        
        QStringList parts = line.split(QRegExp("[,;\\s]"), Qt::SkipEmptyParts);
        if (parts.size() >= 2) {
            bool ok1, ok2;
            double x = parts[0].toDouble(&ok1);
            double y = parts[1].toDouble(&ok2);
            
            if (ok1 && ok2) {
                points.append(QPointF(x, y));
                QString label = parts.size() > 2 ? parts[2] : "";
                data.append({x, y, label});
            }
        }
    }
    
    file.close();
    
    if (!points.isEmpty()) {
        functionPoints.append(points);
        functionColors.append(currentLineColor);
        functionExpressions.append("Данные из файла");
        dataPoints = data;
        update();
    }
}


void GraphWidget::setBackgroundColor(const QColor &color)
{
    backgroundColor = color;
    update();
}

void GraphWidget::setLineColor(const QColor &color)
{
    currentLineColor = color;
    update();
}

void GraphWidget::setPointSize(int size)
{
    pointSize = size;
    update();
}

void GraphWidget::setSelectionMode(bool enabled)
{
    selectionMode = enabled;
    if (!enabled) {
        nearestPoint.color = Qt::transparent;
    }
    update();
}

void GraphWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    painter.fillRect(rect(), backgroundColor);
    drawCoordinateSystem(painter);
    
    for (int i = 0; i < functionPoints.size(); ++i) {
        drawFunction(painter, functionPoints[i], functionColors[i]);
    }
    
    drawDataPoints(painter);
    drawAnnotations(painter);
    drawSelectedPoints(painter);
}

void GraphWidget::drawCoordinateSystem(QPainter &painter)
{
    drawGrid(painter);
    drawAxes(painter);
}

void GraphWidget::drawGrid(QPainter &painter)
{
    painter.setPen(QPen(QColor(240, 240, 240), 1));
    
    double gridStep = 1.0;
    
    for (double x = qCeil(xMin); x <= xMax; x += gridStep) {
        if (qAbs(x) < 0.001) continue;
        QPointF p1 = graphToWidget(QPointF(x, yMin));
        QPointF p2 = graphToWidget(QPointF(x, yMax));
        if (p1.x() >= 0 && p1.x() <= width()) painter.drawLine(p1, p2);
    }
    
    for (double y = qCeil(yMin); y <= yMax; y += gridStep) {
        if (qAbs(y) < 0.001) continue;
        QPointF p1 = graphToWidget(QPointF(xMin, y));
        QPointF p2 = graphToWidget(QPointF(xMax, y));
        if (p1.y() >= 0 && p1.y() <= height()) painter.drawLine(p1, p2);
    }
}


void GraphWidget::drawAxes(QPainter &painter)
{
    QPointF center = graphToWidget(QPointF(0, 0));
    
    painter.setPen(QPen(Qt::black, 2));
    painter.drawLine(0, center.y(), width(), center.y());
    painter.drawLine(center.x(), 0, center.x(), height());
    
    QFont font = painter.font();
    font.setPointSize(8);
    painter.setFont(font);
    painter.setPen(QPen(Qt::black, 1));
    
    for (double x = qCeil(xMin); x <= xMax; x += 1.0) {
        if (qAbs(x) < 0.001) continue;
        QPointF point = graphToWidget(QPointF(x, 0));
        if (point.x() >= 0 && point.x() <= width()) {
            painter.drawLine(point.x(), center.y() - 3, point.x(), center.y() + 3);
            QString label = qAbs(x - qRound(x)) < 0.001 ? QString::number(qRound(x)) : QString::number(x);
            painter.drawText(QRect(point.x() - 10, center.y() + 5, 20, 12), Qt::AlignCenter, label);
        }
    }
    
    for (double y = qCeil(yMin); y <= yMax; y += 1.0) {
        if (qAbs(y) < 0.001) continue;
        QPointF point = graphToWidget(QPointF(0, y));
        if (point.y() >= 0 && point.y() <= height()) {
            painter.drawLine(center.x() - 3, point.y(), center.x() + 3, point.y());
            QString label = qAbs(y - qRound(y)) < 0.001 ? QString::number(qRound(y)) : QString::number(y);
            painter.drawText(QRect(center.x() + 5, point.y() - 6, 20, 12), Qt::AlignLeft, label);
        }
    }
    
    if (center.x() >= 0 && center.x() <= width() && center.y() >= 0 && center.y() <= height()) {
        painter.drawText(QRect(center.x() + 5, center.y() + 5, 10, 10), "0");
    }
    
    drawAxisArrows(painter, center);
}



void GraphWidget::drawAxisArrows(QPainter &painter, const QPointF &center)
{
    painter.setPen(QPen(Qt::black, 2));
    
    double arrowSize = 8;
    QPointF xArrowEnd(width() - 10, center.y());
    QPointF xArrow1(width() - 10 - arrowSize, center.y() - arrowSize/2);
    QPointF xArrow2(width() - 10 - arrowSize, center.y() + arrowSize/2);
    
    painter.drawLine(center.x(), center.y(), xArrowEnd.x(), xArrowEnd.y());
    painter.drawLine(xArrowEnd, xArrow1);
    painter.drawLine(xArrowEnd, xArrow2);
    painter.drawText(width() - 15, center.y() - 10, "x");
    
    QPointF yArrowEnd(center.x(), 10);
    QPointF yArrow1(center.x() - arrowSize/2, 10 + arrowSize);
    QPointF yArrow2(center.x() + arrowSize/2, 10 + arrowSize);
    
    painter.drawLine(center.x(), center.y(), yArrowEnd.x(), yArrowEnd.y());
    painter.drawLine(yArrowEnd, yArrow1);
    painter.drawLine(yArrowEnd, yArrow2);
    painter.drawText(center.x() + 5, 15, "y");
}


void GraphWidget::drawFunction(QPainter &painter, const QVector<QPointF> &points, const QColor &color)
{
    if (points.size() < 2) return;
    
    painter.setPen(QPen(color, 2));
    
    QPainterPath path;
    bool firstValid = true;
    
    for (int i = 0; i < points.size(); ++i) {
        QPointF widgetPoint = graphToWidget(points[i]);
        
        if (widgetPoint.x() >= -1000 && widgetPoint.x() <= width() + 1000 &&
            widgetPoint.y() >= -1000 && widgetPoint.y() <= height() + 1000) {
            
            if (firstValid) {
                path.moveTo(widgetPoint);
                firstValid = false;
            } else {
                path.lineTo(widgetPoint);
            }
        } else {
            firstValid = true;
        }
    }
    
    painter.drawPath(path);
}


void GraphWidget::drawDataPoints(QPainter &painter)
{
    if (dataPoints.isEmpty()) return;
    
    painter.setPen(QPen(Qt::red, pointSize));
    
    for (const DataPoint &point : dataPoints) {
        QPointF widgetPoint = graphToWidget(QPointF(point.x, point.y));
        painter.drawPoint(widgetPoint);
    }
}



void GraphWidget::drawAnnotations(QPainter &painter)
{
    painter.setPen(QPen(Qt::darkGreen, 1));
    
    for (const Annotation &annotation : annotations) {
        QPointF widgetPos = graphToWidget(annotation.position);
        painter.setPen(annotation.color);
        painter.drawText(widgetPos + QPointF(10, -10), annotation.text);
        painter.setBrush(annotation.color);
        painter.drawEllipse(widgetPos, 3, 3);
    }
}


void GraphWidget::drawSelectedPoints(QPainter &painter)
{
    for (const SelectedPoint &point : selectedPoints) {
        QPointF widgetPos = graphToWidget(point.position);
        
        painter.setPen(QPen(point.color, 3));
        painter.setBrush(QBrush(point.color));
        painter.drawEllipse(widgetPos, 6, 6);
        
        painter.setPen(QPen(Qt::black, 1));
        QString coordText = QString("(%1, %2)").arg(point.position.x(), 0, 'f', 2).arg(point.position.y(), 0, 'f', 2);
        painter.drawText(widgetPos + QPointF(10, -15), coordText);
    }
    
    if (nearestPoint.color != Qt::transparent) {
        QPointF widgetPos = graphToWidget(nearestPoint.position);
        
        painter.setPen(QPen(Qt::magenta, 2, Qt::DotLine));
        painter.drawLine(0, widgetPos.y(), width(), widgetPos.y());
        painter.drawLine(widgetPos.x(), 0, widgetPos.x(), height());
        
        painter.setPen(QPen(Qt::magenta, 3));
        painter.setBrush(QBrush(Qt::magenta));
        painter.drawEllipse(widgetPos, 5, 5);
        
        painter.setPen(QPen(Qt::darkMagenta, 1));
        painter.drawText(widgetPos + QPointF(10, -15), nearestPoint.coordinates);
    }
}


void GraphWidget::findNearestPoint(const QPointF &graphPoint)
{
    double minDistance = 1000;
    nearestPoint.color = Qt::transparent;
    
    for (int i = 0; i < functionPoints.size(); ++i) {
        for (int j = 0; j < functionPoints[i].size(); ++j) {
            QPointF point = functionPoints[i][j];
            double distance = qAbs(point.x() - graphPoint.x());
            
            if (distance < minDistance && distance < 0.5) {
                minDistance = distance;
                nearestPoint.position = point;
                nearestPoint.color = functionColors[i];
                nearestPoint.coordinates = QString("(%1, %2)").arg(point.x(), 0, 'f', 2).arg(point.y(), 0, 'f', 2);
            }
        }
    }
    
    for (const DataPoint &point : dataPoints) {
        double distance = qSqrt(qPow(point.x - graphPoint.x(), 2) + qPow(point.y - graphPoint.y(), 2));
        
        if (distance < minDistance && distance < 0.3) {
            minDistance = distance;
            nearestPoint.position = QPointF(point.x, point.y);
            nearestPoint.color = Qt::red;
            nearestPoint.coordinates = QString("(%1, %2)").arg(point.x, 0, 'f', 2).arg(point.y, 0, 'f', 2);
        }
    }
    
    update();
}

void GraphWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        lastMousePos = event->pos();
        
        if (selectionMode) {
            QPointF graphPoint = widgetToGraph(event->pos());
            Q_UNUSED(graphPoint);
            
            if (nearestPoint.color != Qt::transparent) {
                selectedPoints.append(nearestPoint);
                emit pointSelected(nearestPoint.position.x(), nearestPoint.position.y());
                nearestPoint.color = Qt::transparent;
                update();
            }
        }
    }
}


void GraphWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (event->buttons() & Qt::LeftButton && !selectionMode) {
        QPoint delta = event->pos() - lastMousePos;
        offset += delta;
        lastMousePos = event->pos();
        update();
    }
    
    if (selectionMode) {
        QPointF graphPoint = widgetToGraph(event->pos());
        findNearestPoint(graphPoint);
    }
}

void GraphWidget::wheelEvent(QWheelEvent *event)
{
    double scaleFactor = 1.1;
    if (event->angleDelta().y() > 0) {
        scale *= scaleFactor;
    } else {
        scale /= scaleFactor;
    }
    update();
}

void GraphWidget::resizeEvent(QResizeEvent *event)
{
    Q_UNUSED(event);
    update();
}

QPointF GraphWidget::graphToWidget(const QPointF &point) const
{
    QPointF center(width() / 2.0 + offset.x(), height() / 2.0 - offset.y());
    return QPointF(center.x() + point.x() * scale, center.y() - point.y() * scale);
}

QPointF GraphWidget::widgetToGraph(const QPointF &point) const
{
    QPointF center(width() / 2.0 + offset.x(), height() / 2.0 - offset.y());
    return QPointF((point.x() - center.x()) / scale, (center.y() - point.y()) / scale);
}
