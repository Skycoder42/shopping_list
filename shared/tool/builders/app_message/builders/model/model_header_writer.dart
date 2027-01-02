import 'dart:io';

import 'package:source_helper/source_helper.dart';

import '../../model/app_message_config.dart';
import '../../model/app_message_field.dart';
import '../../util/formatting_sink.dart';
import '../../util/indented_sink.dart';

class ModelHeaderWriter() {
  Future<void> writeHeader(
    Directory dir,
    String name,
    AppMessage message, {
    bool vector = false,
  }) async {
    final snakeName = name.snake;
    final headerFile = File.fromUri(dir.uri.resolve('$snakeName.h'));
    final headerSink = await headerFile.openWriteFormatted();
    try {
      headerSink
        ..writeln('#pragma once')
        ..writeln()
        ..writeln('#include "util/base.h" // IWYU pragma: keep');
      if (vector) {
        headerSink.writeln('#include "util/vec.h"');
      }
      headerSink.writeln();
      for (final include in _resolveIncludes(message.values)) {
        headerSink.writeln('#include "$include"');
      }
      headerSink
        ..writeln()
        ..writeln('typedef struct {');

      final fieldSink = headerSink.indent;
      for (final MapEntry(key: fieldName, value: field) in message.entries) {
        fieldSink
          ..write(_resolveWatchType(field))
          ..write(' ')
          ..write(fieldName)
          ..writeln(';');
      }

      headerSink
        ..writeln('} $name;')
        ..writeln()
        ..writeln('void ${snakeName}_release($name *this);')
        ..writeln()
        ..writeln('void ${snakeName}_move($name *dest, $name *src);')
        ..writeln()
        ..writeln(
          'DictionaryResult ${snakeName}_serialize '
          '(DictionaryIterator* dict, const $name *this);',
        )
        ..writeln()
        ..writeln(
          'DictionaryResult ${snakeName}_deserialize '
          '(DictionaryIterator* dict, $name *this);',
        )
        ..writeln()
        ..writeln('DEFINE_AUTO_RELEASE($name, ${snakeName}_release)')
        ..writeln();

      if (vector) {
        headerSink
          ..writeln('VEC_DECLARE($name, ${snakeName}_vector)')
          ..writeln();
      }
    } finally {
      await headerSink.flush();
      await headerSink.close();
    }
  }

  Set<String> _resolveIncludes(Iterable<AppMessageField> fields) => {
    for (final field in fields)
      if (field case AppMessageModelField(:final name))
        'data/models/${name.snake}.h',
  };

  String _resolveWatchType(AppMessageField field) => switch (field) {
    AppMessageBoolField() => 'bool',
    AppMessageUuidField() => 'Uuid',
    AppMessageStringField() => 'const char *',
    AppMessageUint8Field() => 'uint8_t',
    AppMessageUint16Field() => 'uint16_t',
    AppMessageUint32Field() => 'uint32_t',
    AppMessageUint64Field() => 'uint64_t',
    AppMessageInt8Field() => 'int8_t',
    AppMessageInt16Field() => 'int16_t',
    AppMessageInt32Field() => 'int32_t',
    AppMessageInt64Field() => 'int64_t',
    AppMessageModelField(:final name) => name,
  };
}
