import 'dart:io';

import 'package:freezed_annotation/freezed_annotation.dart';
import 'package:source_helper/source_helper.dart';

import '../../model/app_message_config.dart';
import '../../model/app_message_field.dart';
import '../../util/formatting_sink.dart';
import '../../util/indented_sink.dart';

part 'model_source_writer.freezed.dart';

@freezed
sealed class _DictMethod with _$DictMethod {
  const factory simple(String method) = _SimpleDictMethod;
  const factory data(String type) = _DataDictMethod;
  const factory model(String method) = _ModelDictMethod;
}

class ModelSourceWriter() {
  Future<void> writeSource(
    Directory dir,
    String name,
    AppMessage message, {
    bool vector = false,
  }) async {
    final snakeName = name.snake;
    final sourceFile = File.fromUri(dir.uri.resolve('$snakeName.c'));
    final sourceSink = await sourceFile.openWriteFormatted();
    try {
      sourceSink
        ..writeln('#include "$snakeName.h"')
        ..writeln()
        ..writeln('void ${snakeName}_release($name *this) {')
        ..indent.writeln('if (!this) {')
        ..indent.indent.writeln('return;')
        ..indent.writeln('}');

      for (final MapEntry(key: fieldName, value: field) in message.entries) {
        switch (field) {
          case AppMessageStringField():
            sourceSink.indent.writeln(
              'free((char*)(uintptr_t)this->$fieldName);',
            );
          case AppMessageModelField(:final name):
            sourceSink.indent.writeln(
              '${name.snake}_release(&(this->$fieldName));',
            );
          default:
            break;
        }
      }

      sourceSink
        ..indent.writeln('*this = ($name){0};')
        ..writeln('}')
        ..writeln()
        ..writeln('void ${snakeName}_move($name *dest, $name *src) {')
        ..indent.writeln('ASSERT(src && dest && src != dest);')
        ..indent.writeln('${snakeName}_release(dest);')
        ..indent.writeln('*dest = *src;')
        ..indent.writeln('*src = ($name){0};')
        ..writeln('}')
        ..writeln()
        ..writeln(
          'DictionaryResult ${snakeName}_serialize '
          '(DictionaryIterator* dict, const $name *this) {',
        )
        ..indent.writeln('ASSERT(dict && this);')
        ..indent.write('DictionaryResult result = DICT_OK;')
        ..indent.writeln();

      for (final MapEntry(key: fieldName, value: field) in message.entries) {
        switch (_serializeMethod(field)) {
          case _SimpleDictMethod(:final method):
            sourceSink.indent.writeln(
              'result = $method(dict, MESSAGE_KEY_$fieldName, '
              'this->$fieldName);',
            );
          case _DataDictMethod(:final type):
            sourceSink.indent.writeln(
              'result = dict_write_data(dict, MESSAGE_KEY_$fieldName, '
              '(const uint8_t *)&(this->$fieldName), sizeof($type));',
            );
          case _ModelDictMethod(:final method):
            sourceSink.indent.writeln(
              'result = $method(dict, &(this->$fieldName));',
            );
        }
        sourceSink
          ..indent.writeln('if (result != DICT_OK) { return result; }')
          ..writeln();
      }
      sourceSink
        ..indent.writeln('return DICT_OK;')
        ..writeln('}')
        ..writeln();

      if (vector) {
        sourceSink
          ..writeln(
            'VEC_DEFINE($name, ${snakeName}_vector, ${snakeName}_release)',
          )
          ..writeln();
      }
    } finally {
      await sourceSink.flush();
      await sourceSink.close();
    }
  }

  _DictMethod _serializeMethod(AppMessageField field) => switch (field) {
    AppMessageBoolField() => const .simple('dict_write_bool'),
    AppMessageUuidField() => const .data('Uuid'),
    AppMessageStringField() => const .simple('dict_write_cstring'),
    AppMessageUint8Field() => const .simple('dict_write_uint8'),
    AppMessageUint16Field() => const .simple('dict_write_uint16'),
    AppMessageUint32Field() => const .simple('dict_write_uint32'),
    AppMessageInt8Field() => const .simple('dict_write_int8'),
    AppMessageInt16Field() => const .simple('dict_write_int16'),
    AppMessageInt32Field() => const .simple('dict_write_int32'),
    AppMessageModelField(:final name) => .model('${name.snake}_serialize'),
  };
}
