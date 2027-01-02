import 'dart:io';

import 'package:source_helper/source_helper.dart';

import '../../model/app_message_config.dart';
import '../../util/formatting_sink.dart';
import '../../util/indented_sink.dart';

class WatchHeaderWriter() {
  Future<void> writeHeader(
    Directory servicesDir,
    AppMessageConfig config,
  ) async {
    final headerFile = File.fromUri(servicesDir.uri.resolve('sync_service.h'));
    final headerSink = await headerFile.openWriteFormatted();
    try {
      headerSink
        ..writeln('#pragma once')
        ..writeln()
        ..writeln('#include <util/base.h>')
        ..writeln();

      for (final (groupName, messageNames) in config.targetGroups.entries.map(
        (tg) => (tg.key, tg.value.all.keys),
      )) {
        for (final messageName in messageNames) {
          headerSink.writeln(
            '#include "../models/messages/${groupName.snake}/${groupName.snake}_${messageName.snake}.h"',
          );
        }
      }

      headerSink
        ..writeln()
        ..writeln('AppMessageResult sync_service_init(void);')
        ..writeln('void sync_service_deinit(void);')
        ..writeln();

      for (final MapEntry(key: groupName, value: (:app, :watch))
          in config.targetGroups.entries) {
        final methodPrefix = 'sync_service_${groupName.snake}';
        final structPrefix = 'SyncService${groupName.pascal}';

        headerSink.writeln('typedef struct {');

        final callbackSink = headerSink.indent;
        for (final messageName in app.keys) {
          callbackSink
            ..write('void (*on_${messageName.snake})')
            ..writeln(
              '(const ${groupName.pascal}${messageName.pascal} *message);',
            );
        }

        headerSink
          ..writeln('} ${structPrefix}Callbacks;')
          ..writeln();

        for (final messageName in watch.keys) {
          headerSink
            ..write('AppMessageResult ${methodPrefix}_${messageName.snake}')
            ..writeln(
              '(const ${groupName.pascal}${messageName.pascal} *message);',
            );
        }

        headerSink
          ..write('bool ${methodPrefix}_register_callbacks')
          ..writeln('(void *context, ${structPrefix}Callbacks callbacks);')
          ..writeln();
      }
    } finally {
      await headerSink.flush();
      await headerSink.close();
    }
  }
}
