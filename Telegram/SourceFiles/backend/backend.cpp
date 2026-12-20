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

[[nodiscard]] Info ParseOne(const QJsonObject &object) {
	auto result = Info();
	result.id = object.value("id").toString();
	result.displayName = object.value("displayName").toString();
	result.apiId = object.value("apiId").toInt();
	result.apiHash = object.value("apiHash").toString();
	const auto dcs = object.value("dcOptions").toArray();
	for (const auto &value : dcs) {
		const auto dc = value.toObject();
		result.dcOptions.push_back(Endpoint{
			.dcId = dc.value("id").toInt(2),
			.ip = dc.value("ip").toString(),
			.port = dc.value("port").toInt(443),
			.mediaOnly = dc.value("media").toBool(false),
		});
	}
	return result;
}

[[nodiscard]] QJsonObject SerializeOne(const Info &info) {
	auto object = QJsonObject();
	object.insert("id", info.id);
	object.insert("displayName", info.displayName);
	object.insert("apiId", info.apiId);
	object.insert("apiHash", info.apiHash);
	auto dcs = QJsonArray();
	for (const auto &dc : info.dcOptions) {
		auto entry = QJsonObject();
		entry.insert("id", dc.dcId);
		entry.insert("ip", dc.ip);
		entry.insert("port", dc.port);
		entry.insert("media", dc.mediaOnly);
		dcs.push_back(entry);
	}
	object.insert("dcOptions", dcs);
	return object;
}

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

bool IsValid(const Info &info) {
	if (IsOfficial(info) || info.id.isEmpty() || info.apiId <= 0) {
		return false;
	}
	for (const auto &dc : info.dcOptions) {
		if (dc.ip.isEmpty() || dc.port <= 0 || dc.port > 65535) {
			return false;
		}
	}
	return !info.apiHash.isEmpty();
}

List FromJson(const QByteArray &json) {
	auto result = List();
	const auto doc = QJsonDocument::fromJson(json);
	const auto append = [&](const QJsonValue &value) {
		if (value.isObject()) {
			result.push_back(ParseOne(value.toObject()));
		}
	};
	if (doc.isObject()) {
		const auto array = doc.object().value("backends");
		if (array.isArray()) {
			for (const auto &value : array.toArray()) {
				append(value);
			}
		} else {
			append(doc.object());
		}
	} else if (doc.isArray()) {
		for (const auto &value : doc.array()) {
			append(value);
		}
	}
	return result;
}

QByteArray ToJson(const List &list) {
	auto array = QJsonArray();
	for (const auto &info : list) {
		if (!IsOfficial(info)) {
			array.push_back(SerializeOne(info));
		}
	}
	auto object = QJsonObject();
	object.insert("backends", array);
	return QJsonDocument(object).toJson(QJsonDocument::Indented);
}

std::optional<Info> Find(const List &list, const QString &id) {
	for (const auto &info : list) {
		if (info.id == id) {
			return info;
		}
	}
	return std::nullopt;
}

List Upsert(const List &list, const Info &info) {
	auto result = list;
	for (auto &existing : result) {
		if (existing.id == info.id) {
			existing = info;
			return result;
		}
	}
	result.push_back(info);
	return result;
}

List Remove(const List &list, const QString &id) {
	auto result = List();
	for (const auto &info : list) {
		if (info.id != id) {
			result.push_back(info);
		}
	}
	return result;
}

} // namespace Backend
