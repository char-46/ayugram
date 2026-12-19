// This is the source code of AyuGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @char46, 2026
#include "backend/backend.h"

#include "config.h"

#include <QtCore/QJsonArray>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtCore/QJsonValue>

namespace Backend {
namespace {

constexpr auto kOfficialId = "official";

} // namespace

Info Official() {
	return Info{
		.id = kOfficialId,
		.displayName = "Telegram",
		.apiId = ApiId,
		.apiHash = QString::fromUtf8(ApiHash),
	};
}

bool IsOfficial(const Info &info) {
	return info.id.isEmpty() || info.id == kOfficialId;
}

Info FromJson(const QByteArray &json) {
	auto result = Info();
	const auto doc = QJsonDocument::fromJson(json);
	if (!doc.isObject()) {
		return result;
	}
	const auto object = doc.object();
	result.id = object.value("id").toString();
	result.displayName = object.value("displayName").toString();
	result.apiId = object.value("apiId").toInt();
	result.apiHash = object.value("apiHash").toString();
	const auto dcs = object.value("dcOptions").toArray();
	for (const auto &value : dcs) {
		const auto dc = value.toObject();
		result.dcOptions.push_back(Endpoint{
			.ip = dc.value("ip").toString(),
			.port = dc.value("port").toInt(443),
		});
	}
	return result;
}

QByteArray ToJson(const Info &info) {
	auto object = QJsonObject();
	object.insert("id", info.id);
	object.insert("displayName", info.displayName);
	object.insert("apiId", info.apiId);
	object.insert("apiHash", info.apiHash);
	auto dcs = QJsonArray();
	for (const auto &dc : info.dcOptions) {
		auto entry = QJsonObject();
		entry.insert("ip", dc.ip);
		entry.insert("port", dc.port);
		dcs.push_back(entry);
	}
	object.insert("dcOptions", dcs);
	return QJsonDocument(object).toJson(QJsonDocument::Compact);
}

} // namespace Backend
