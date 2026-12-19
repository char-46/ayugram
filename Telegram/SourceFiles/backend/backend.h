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
	QString ip;
	int port = 443;
};

struct Info {
	QString id;
	QString displayName;
	int apiId = 0;
	QString apiHash;
	std::vector<Endpoint> dcOptions;
};

[[nodiscard]] Info Official();
[[nodiscard]] bool IsOfficial(const Info &info);
[[nodiscard]] Info FromJson(const QByteArray &json);
[[nodiscard]] QByteArray ToJson(const Info &info);

} // namespace Backend
