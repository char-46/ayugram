// This is the source code of AyuGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @char46, 2026
#pragma once

#include <QtCore/QByteArray>
#include <QtCore/QString>
#include <vector>

namespace Backend {

struct Endpoint {
	int dcId = 2;
	QString ip;
	int port = 443;
	bool mediaOnly = false;
};

struct Info {
	QString id;
	QString displayName;
	int apiId = 0;
	QString apiHash;
	std::vector<Endpoint> dcOptions;
};

[[nodiscard]] inline bool operator==(const Endpoint &a, const Endpoint &b) {
	return (a.dcId == b.dcId)
		&& (a.ip == b.ip)
		&& (a.port == b.port)
		&& (a.mediaOnly == b.mediaOnly);
}

[[nodiscard]] inline bool operator==(const Info &a, const Info &b) {
	return (a.id == b.id)
		&& (a.displayName == b.displayName)
		&& (a.apiId == b.apiId)
		&& (a.apiHash == b.apiHash)
		&& (a.dcOptions == b.dcOptions);
}

using List = std::vector<Info>;

[[nodiscard]] Info Official();
[[nodiscard]] bool IsOfficial(const Info &info);
[[nodiscard]] bool IsValid(const Info &info);

// Accepts either a single backend object or an array of them.
[[nodiscard]] List FromJson(const QByteArray &json);
[[nodiscard]] QByteArray ToJson(const List &list);

[[nodiscard]] std::optional<Info> Find(const List &list, const QString &id);
// Adds or replaces by id, returns the stored list.
[[nodiscard]] List Upsert(const List &list, const Info &info);
[[nodiscard]] List Remove(const List &list, const QString &id);

} // namespace Backend
