#include "lmao_module_plugin.h"
#include "agent_list_model.h"
#include "logos_api.h"
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include <QByteArray>

LmaoModulePlugin::LmaoModulePlugin(QObject* parent)
    : QObject(parent)
{
    qDebug() << "LmaoModulePlugin: Constructor";
}

LmaoModulePlugin::~LmaoModulePlugin()
{
    qDebug() << "LmaoModulePlugin: Destructor";
}

void LmaoModulePlugin::initLogos(LogosAPI* api)
{
    qDebug() << "LmaoModulePlugin: initLogos";
    m_logosAPI = api;

    m_model = new AgentListModel(this);

    emit eventResponse("initialized", QVariantList() << "lmao_module" << "1.0.0");
}

/*static*/
QString LmaoModulePlugin::callFfiStr(char* raw)
{
    if (!raw) {
        return QStringLiteral(R"({"success":false,"error":"FFI returned null"})");
    }
    QString result = QString::fromUtf8(raw);
    lmao_free_string(raw);
    return result;
}

QString LmaoModulePlugin::discoverAgents(const QString& timeoutMs)
{
    qDebug() << "LmaoModulePlugin::discoverAgents timeout=" << timeoutMs;

    QJsonObject obj;
    bool ok = false;
    int timeout = timeoutMs.toInt(&ok);
    obj[QLatin1String("timeout_ms")] = ok ? timeout : 5000;
    const QByteArray argsUtf8 = QJsonDocument(obj).toJson(QJsonDocument::Compact);

    const QString result = callFfiStr(lmao_discover_agents(argsUtf8.constData()));
    emit eventResponse("agentsDiscovered", QVariantList() << result);
    return result;
}

QString LmaoModulePlugin::sendTask(const QString& agentPubkey, const QString& taskText)
{
    qDebug() << "LmaoModulePlugin::sendTask to=" << agentPubkey;

    QJsonObject obj;
    obj[QLatin1String("agent_pubkey")] = agentPubkey;
    obj[QLatin1String("task_text")] = taskText;
    const QByteArray argsUtf8 = QJsonDocument(obj).toJson(QJsonDocument::Compact);

    const QString result = callFfiStr(lmao_send_task(argsUtf8.constData()));
    emit eventResponse("taskSent", QVariantList() << result);
    return result;
}

QString LmaoModulePlugin::getAgentCard()
{
    qDebug() << "LmaoModulePlugin::getAgentCard";

    const QString result = callFfiStr(lmao_get_agent_card());
    return result;
}
