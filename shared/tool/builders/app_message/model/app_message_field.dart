import 'package:freezed_annotation/freezed_annotation.dart';

import '../../yaml_serializable.dart';

part 'app_message_field.freezed.dart';
part 'app_message_field.g.dart';

@Freezed(unionKey: 'type', fromJson: true, toJson: true)
sealed class AppMessageField with _$AppMessageField {
  @yamlSerializable
  @FreezedUnionValue('bool')
  const factory boolean({
    @Default(false) bool nullable,
    @JsonKey(name: 'default') bool? defaultValue,
  }) = AppMessageBoolField;

  @yamlSerializable
  const factory uuid({
    @Default(false) bool nullable,
    @JsonKey(name: 'default') String? defaultValue,
  }) = AppMessageUuidField;

  @yamlSerializable
  const factory string({
    int? maxLen,
    @Default(false) bool nullable,
    @JsonKey(name: 'default') String? defaultValue,
  }) = AppMessageStringField;

  @yamlSerializable
  const factory uint8({
    @Default(false) bool nullable,
    @JsonKey(name: 'default') int? defaultValue,
  }) = AppMessageUint8Field;
  @yamlSerializable
  const factory uint16({
    @Default(false) bool nullable,
    @JsonKey(name: 'default') int? defaultValue,
  }) = AppMessageUint16Field;
  @yamlSerializable
  const factory uint32({
    @Default(false) bool nullable,
    @JsonKey(name: 'default') int? defaultValue,
  }) = AppMessageUint32Field;
  @yamlSerializable
  const factory uint64({
    @Default(false) bool nullable,
    @JsonKey(name: 'default') int? defaultValue,
  }) = AppMessageUint64Field;

  @yamlSerializable
  const factory int8({
    @Default(false) bool nullable,
    @JsonKey(name: 'default') int? defaultValue,
  }) = AppMessageInt8Field;
  @yamlSerializable
  const factory int16({
    @Default(false) bool nullable,
    @JsonKey(name: 'default') int? defaultValue,
  }) = AppMessageInt16Field;
  @yamlSerializable
  const factory int32({
    @Default(false) bool nullable,
    @JsonKey(name: 'default') int? defaultValue,
  }) = AppMessageInt32Field;
  @yamlSerializable
  const factory int64({
    @Default(false) bool nullable,
    @JsonKey(name: 'default') int? defaultValue,
  }) = AppMessageInt64Field;

  factory fromJson(dynamic json) => switch (json) {
    final String str when str.endsWith('?') => .fromJson(
      str.substring(0, str.length - 1),
    ).copyWith(nullable: true),
    String() => _$AppMessageFieldFromJson({'type': json}),
    Map() => _$AppMessageFieldFromJson(json.cast<String, dynamic>()),
    _ => throw FormatException(
      'Unsupported JSON type for AppMessageField: ${json.runtimeType}',
      json,
    ),
  };
}
