import 'package:freezed_annotation/freezed_annotation.dart';

import '../../yaml_serializable.dart';

part 'app_message_field.freezed.dart';
part 'app_message_field.g.dart';

@Freezed(unionKey: 'type', fromJson: true, toJson: true)
sealed class AppMessageField with _$AppMessageField {
  @yamlSerializable
  @FreezedUnionValue('bool')
  const factory boolean({@JsonKey(name: 'default') bool? defaultValue}) =
      AppMessageBoolField;

  @yamlSerializable
  const factory uuid({@JsonKey(name: 'default') String? defaultValue}) =
      AppMessageUuidField;

  @yamlSerializable
  const factory string({
    int? maxLen,
    @JsonKey(name: 'default') String? defaultValue,
  }) = AppMessageStringField;

  @yamlSerializable
  const factory uint8({@JsonKey(name: 'default') int? defaultValue}) =
      AppMessageUint8Field;
  @yamlSerializable
  const factory uint16({@JsonKey(name: 'default') int? defaultValue}) =
      AppMessageUint16Field;
  @yamlSerializable
  const factory uint32({@JsonKey(name: 'default') int? defaultValue}) =
      AppMessageUint32Field;
  @yamlSerializable
  const factory uint64({@JsonKey(name: 'default') int? defaultValue}) =
      AppMessageUint64Field;

  @yamlSerializable
  const factory int8({@JsonKey(name: 'default') int? defaultValue}) =
      AppMessageInt8Field;
  @yamlSerializable
  const factory int16({@JsonKey(name: 'default') int? defaultValue}) =
      AppMessageInt16Field;
  @yamlSerializable
  const factory int32({@JsonKey(name: 'default') int? defaultValue}) =
      AppMessageInt32Field;
  @yamlSerializable
  const factory int64({@JsonKey(name: 'default') int? defaultValue}) =
      AppMessageInt64Field;

  const factory model({
    required String name,
    @JsonKey(name: 'default') int? defaultValue,
  }) = AppMessageModelField;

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
}
