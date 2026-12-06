#include "ImageInspector.h"

#include <QFile>
#include <QCryptographicHash>
#include <QDataStream>
#include <QtEndian>

namespace {
quint32 readLe32(const QByteArray& bytes, qsizetype offset)
{
    if (offset < 0 || offset + 4 > bytes.size())
        return 0;
    return qFromLittleEndian<quint32>(
        reinterpret_cast<const uchar*>(bytes.constData() + offset));
}

QString humanSize(qint64 bytes)
{
    const double mib = static_cast<double>(bytes) / (1024.0 * 1024.0);
    const double mb = static_cast<double>(bytes) / 1'000'000.0;
    return QString("%1 bytes  |  %2 MB  |  %3 MiB")
        .arg(bytes)
        .arg(mb, 0, 'f', 2)
        .arg(mib, 0, 'f', 2);
}
}

ImageReport ImageInspector::inspect(const QString& path)
{
    ImageReport report;
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        report.warning = "Could not open the selected file: " + file.errorString();
        return report;
    }

    const qint64 totalSize = file.size();
    const QByteArray header = file.read(4096);
    if (header.isEmpty()) {
        report.warning = "The selected file is empty or unreadable.";
        return report;
    }

    report.readable = true;
    report.size = humanSize(totalSize);

    QCryptographicHash hash(QCryptographicHash::Sha256);
    if (!file.seek(0)) {
        report.warning = "Image opened, but SHA-256 calculation could not start.";
    } else {
        while (!file.atEnd()) {
            const QByteArray chunk = file.read(1024 * 1024);
            if (chunk.isEmpty() && file.error() != QFileDevice::NoError)
                break;
            hash.addData(chunk);
        }
        report.sha256 = QString::fromLatin1(hash.result().toHex());
    }

    if (header.startsWith("ANDROID!")) {
        report.format = "Android boot image (ANDROID! magic)";
        const quint32 kernelSize = readLe32(header, 8);
        const quint32 ramdiskSize = readLe32(header, 16);
        const quint32 secondSize = readLe32(header, 24);
        const quint32 pageSize = readLe32(header, 36);
        const quint32 headerVersion = readLe32(header, 40);

        report.details =
            "Recognized Android boot-image magic.\n"
            "Header version field (legacy offset): " + QString::number(headerVersion) +
            "\nKernel size field: " + QString::number(kernelSize) + " bytes" +
            "\nRamdisk size field: " + QString::number(ramdiskSize) + " bytes" +
            "\nSecond-stage size field: " + QString::number(secondSize) + " bytes" +
            "\nPage-size field: " + QString::number(pageSize) + " bytes";

        report.warning =
            "This is a preliminary magic/header check, not a complete boot-image parser. "
            "Android boot header layouts vary by version and vendor. A recovery image may "
            "also be packaged in a vendor-specific format. No emulation or boot test has occurred.";
    } else if (header.startsWith("VNDRBOOT")) {
        report.format = "Android vendor boot image (VNDRBOOT magic)";
        report.details = "Vendor boot image magic detected. A version-aware vendor_boot parser is not included yet.";
        report.warning = "Detection only. This file is not being booted or emulated.";
    } else {
        report.format = "Unknown / vendor-specific image";
        report.details = "No recognized Android boot-image magic was found at offset 0.";
        report.warning =
            "The image may use a vendor-specific wrapper, appended payload, or another format. "
            "Unknown does not mean invalid. No emulation or boot test has occurred.";
    }

    return report;
}
