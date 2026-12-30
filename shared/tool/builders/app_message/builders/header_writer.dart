import 'dart:io';

import 'package:source_helper/source_helper.dart';

import '../model/app_message_config.dart';
import '../model/app_message_field.dart';
import '../util/formatting_sink.dart';
import '../util/indented_sink.dart';

class HeaderWriter() {
  Future<void> writeHeader(
    Directory dir,
    String name,
    AppMessage message,
  ) async {
    final snakeName = name.snake;
    final headerFile = File.fromUri(dir.uri.resolve('$snakeName.h'));
    final headerSink = await headerFile.openWriteFormatted();
    try {
      headerSink
        ..writeln('#pragma once')
        ..writeln()
        ..writeln('#include "util/base.h"')
        ..writeln('#include "util/vec.h"')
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
        ..writeln('void ${snakeName}_free($name *this);')
        ..writeln()
        ..writeln('VEC_DECLARE($name, ${snakeName}_vector)')
        ..writeln();
    } finally {
      await headerSink.flush();
      await headerSink.close();
    }
  }

  String _resolveWatchType(AppMessageField field) => switch (field) {
    AppMessageBoolField() => 'bool',
    AppMessageUuidField() => 'Uuid',
    AppMessageStringField() => 'char *',
    AppMessageUint8Field() => 'uint8_t',
    AppMessageUint16Field() => 'uint16_t',
    AppMessageUint32Field() => 'uint32_t',
    AppMessageUint64Field() => 'uint64_t',
    AppMessageInt8Field() => 'int8_t',
    AppMessageInt16Field() => 'int16_t',
    AppMessageInt32Field() => 'int32_t',
    AppMessageInt64Field() => 'int64_t',
    AppMessageModelField(:final name) => 'const $name *',
  };
}
