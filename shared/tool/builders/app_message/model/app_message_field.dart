import 'package:freezed_annotation/freezed_annotation.dart';

import '../../yaml_serializable.dart';

part 'app_message_field.freezed.dart';
part 'app_message_field.g.dart';

@Freezed(unionKey: 'type', fromJson: true, toJson: true)
sealed class const AppMessageField._() with _$AppMessageField {
  @yamlSerializable
  @FreezedUnionValue('bool')
  const factory boolean() = AppMessageBoolField;

  @yamlSerializable
  const factory uuid() = AppMessageUuidField;

  @yamlSerializable
  const factory string({int? maxLen}) = AppMessageStringField;

  @yamlSerializable
  const factory uint8() = AppMessageUint8Field;
  @yamlSerializable
  const factory uint16() = AppMessageUint16Field;
  @yamlSerializable
  const factory uint32() = AppMessageUint32Field;
  @yamlSerializable
  const factory uint64() = AppMessageUint64Field;

  @yamlSerializable
  const factory int8() = AppMessageInt8Field;
  @yamlSerializable
  const factory int16() = AppMessageInt16Field;
  @yamlSerializable
  const factory int32() = AppMessageInt32Field;
  @yamlSerializable
  const factory int64() = AppMessageInt64Field;

  @yamlSerializable
  const factory model({required String name}) = AppMessageModelField;

  factory fromJson(dynamic json) => switch (json) {
    final String str when str.startsWith(r'$') => _$AppMessageFieldFromJson({
      'type': 'model',
      'name': str.substring(1),
    }),
    String() => _$AppMessageFieldFromJson({'type': json}),
    Map() => _$AppMessageFieldFromJson(json.cast<String, dynamic>()),
    _ => throw FormatException(
      'Unsupported JSON type for AppMessageField: ${json.runtimeType}',
      json,
    ),
  };

  int maxPayloadSize(
    int defaultStringSize,
    Map<String, int> modelSizes,
  ) => switch (this) {
    AppMessageBoolField() => 1,
    AppMessageUuidField() => 16,
    AppMessageStringField(:final int? maxLen) => maxLen ?? defaultStringSize,
    AppMessageUint8Field() => 1,
    AppMessageUint16Field() => 2,
    AppMessageUint32Field() => 4,
    AppMessageUint64Field() => 8,
    AppMessageInt8Field() => 1,
    AppMessageInt16Field() => 2,
    AppMessageInt32Field() => 4,
    AppMessageInt64Field() => 8,
    AppMessageModelField(:final name) =>
      modelSizes[name] ??
          (throw FormatException('Missing max payload size for model: $name')),
  };
}
