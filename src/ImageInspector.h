#pragma once

#include <QString>
#include <QFileInfo>

struct ImageReport
{
    bool readable = false;
    QString format;
    QString size;
    QString sha256;
    QString details;
    QString warning;
};

class ImageInspector
{
public:
    static ImageReport inspect(const QString& path);
};
