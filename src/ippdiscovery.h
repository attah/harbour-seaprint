#ifndef IPPDISCOVERY_H
#define IPPDISCOVERY_H
#include <QStringListModel>
#include <QUdpSocket>
#include <QTimer>
#include <QMutex>
#include "bytestream.h"

class IppDiscovery : public  QStringListModel
{
    Q_OBJECT
public:
    static IppDiscovery* instance();

    Q_PROPERTY(QStringList favourites MEMBER _favourites NOTIFY favouritesChanged)

    Q_INVOKABLE void discover();
    Q_INVOKABLE void reset();

    bool resolve(QUrl& url);

signals:
    void favouritesChanged();
    void ignoreSslErrorsChanged();

public slots:
    void readPendingDatagrams();
    void cleanUpdate();
    void update();

protected:
private:
    static IppDiscovery* m_Instance;

    quint16 _transactionid;

    IppDiscovery();
    ~IppDiscovery();
    IppDiscovery(const IppDiscovery &);
    IppDiscovery& operator=(const IppDiscovery &);

    void sendQuery(quint16 qtype, QStringList addr);

    void sendQuery(quint16 qtype, QStringList prefixes, QStringList suffixes);

    void updateAndQueryPtrs(QStringList& ptrs, QStringList new_ptrs);

    void sendPtrQuery();
    void retryPtrQuery();

    // mDNS queries are sent once over UDP and may be lost (or ignored by a busy responder),
    // so repeat the initial query a few times with increasing intervals (RFC 6762, 5.2).
    QTimer _retryTimer;
    int _retryInterval;

    QStringList _ipp;
    QStringList _ipps;
    QMap<QString,QString> _rps;
    QMap<QString,quint16> _ports;
    QMap<QString,QString> _targets;

    QMultiMap<QString,QString> _AAs;
    QMultiMap<QString,QString> _AAAAs;

    QMap<QPair<quint16, QString>, QTime> _outstandingQueries;

    QStringList _favourites;
    QUdpSocket* socket;
};

#endif // IPPDISCOVERY_H
