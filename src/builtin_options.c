#include "builtin_options.h"
#include "explainer.h"
#include "field.h"
#include "scanner.h"
#include "types.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static void explain_fully_connected_options(const uint8_t model[],
                                            bool touched[],
                                            const size_t values[],
                                            size_t value_count);

void scan_builtin_options(const uint8_t model[], bool touched[], size_t base,
                          uint8_t type) {
  explainer_t explainer = NULL;
  switch (type) {
  case 1:
    fprintf(stderr, "Conv2DOptions not implmented yet!\n");
    abort();
  case 2:
    fprintf(stderr, "DepthwiseConv2DOptions not implmented yet!\n");
    abort();
  case 3:
    fprintf(stderr, "ConcatEmbeddingsOptions not implmented yet!\n");
    abort();
  case 4:
    fprintf(stderr, "LSHProjectionOptions not implmented yet!\n");
    abort();
  case 5:
    fprintf(stderr, "Pool2DOptions not implmented yet!\n");
    abort();
  case 6:
    fprintf(stderr, "SVDFOptions not implmented yet!\n");
    abort();
  case 7:
    fprintf(stderr, "RNNOptions not implmented yet!\n");
    abort();
  case 8:
    explainer = explain_fully_connected_options;
    break;
  case 9:
    fprintf(stderr, "SoftmaxOptions not implmented yet!\n");
    abort();
  case 10:
    fprintf(stderr, "ConcatenationOptions not implmented yet!\n");
    abort();
  case 11:
    fprintf(stderr, "AddOptions not implmented yet!\n");
    abort();
  case 12:
    fprintf(stderr, "L2NormOptions not implmented yet!\n");
    abort();
  case 13:
    fprintf(stderr, "LocalResponseNormalizationOptions not implmented yet!\n");
    abort();
  case 14:
    fprintf(stderr, "LSTMOptions not implmented yet!\n");
    abort();
  case 15:
    fprintf(stderr, "ResizeBilinearOptions not implmented yet!\n");
    abort();
  case 16:
    fprintf(stderr, "CallOptions not implmented yet!\n");
    abort();
  case 17:
    fprintf(stderr, "ReshapeOptions not implmented yet!\n");
    abort();
  case 18:
    fprintf(stderr, "SkipGramOptions not implmented yet!\n");
    abort();
  case 19:
    fprintf(stderr, "SpaceToDepthOptions not implmented yet!\n");
    abort();
  case 20:
    fprintf(stderr, "EmbeddingLookupSparseOptions not implmented yet!\n");
    abort();
  case 21:
    fprintf(stderr, "MulOptions not implmented yet!\n");
    abort();
  case 22:
    fprintf(stderr, "PadOptions not implmented yet!\n");
    abort();
  case 23:
    fprintf(stderr, "GatherOptions not implmented yet!\n");
    abort();
  case 24:
    fprintf(stderr, "BatchToSpaceNDOptions not implmented yet!\n");
    abort();
  case 25:
    fprintf(stderr, "SpaceToBatchNDOptions not implmented yet!\n");
    abort();
  case 26:
    fprintf(stderr, "TransposeOptions not implmented yet!\n");
    abort();
  case 27:
    fprintf(stderr, "ReducerOptions not implmented yet!\n");
    abort();
  case 28:
    fprintf(stderr, "SubOptions not implmented yet!\n");
    abort();
  case 29:
    fprintf(stderr, "DivOptions not implmented yet!\n");
    abort();
  case 30:
    fprintf(stderr, "SqueezeOptions not implmented yet!\n");
    abort();
  case 31:
    fprintf(stderr, "SequenceRNNOptions not implmented yet!\n");
    abort();
  case 32:
    fprintf(stderr, "StridedSliceOptions not implmented yet!\n");
    abort();
  case 33:
    fprintf(stderr, "ExpOptions not implmented yet!\n");
    abort();
  case 34:
    fprintf(stderr, "TopKV2Options not implmented yet!\n");
    abort();
  case 35:
    fprintf(stderr, "SplitOptions not implmented yet!\n");
    abort();
  case 36:
    fprintf(stderr, "LogSoftmaxOptions not implmented yet!\n");
    abort();
  case 37:
    fprintf(stderr, "CastOptions not implmented yet!\n");
    abort();
  case 38:
    fprintf(stderr, "DequantizeOptions not implmented yet!\n");
    abort();
  case 39:
    fprintf(stderr, "MaximumMinimumOptions not implmented yet!\n");
    abort();
  case 40:
    fprintf(stderr, "ArgMaxOptions not implmented yet!\n");
    abort();
  case 41:
    fprintf(stderr, "LessOptions not implmented yet!\n");
    abort();
  case 42:
    fprintf(stderr, "NegOptions not implmented yet!\n");
    abort();
  case 43:
    fprintf(stderr, "PadV2Options not implmented yet!\n");
    abort();
  case 44:
    fprintf(stderr, "GreaterOptions not implmented yet!\n");
    abort();
  case 45:
    fprintf(stderr, "GreaterEqualOptions not implmented yet!\n");
    abort();
  case 46:
    fprintf(stderr, "LessEqualOptions not implmented yet!\n");
    abort();
  case 47:
    fprintf(stderr, "SelectOptions not implmented yet!\n");
    abort();
  case 48:
    fprintf(stderr, "SliceOptions not implmented yet!\n");
    abort();
  case 49:
    fprintf(stderr, "TransposeConvOptions not implmented yet!\n");
    abort();
  case 50:
    fprintf(stderr, "SparseToDenseOptions not implmented yet!\n");
    abort();
  case 51:
    fprintf(stderr, "TileOptions not implmented yet!\n");
    abort();
  case 52:
    fprintf(stderr, "ExpandDimsOptions not implmented yet!\n");
    abort();
  case 53:
    fprintf(stderr, "EqualOptions not implmented yet!\n");
    abort();
  case 54:
    fprintf(stderr, "NotEqualOptions not implmented yet!\n");
    abort();
  case 55:
    fprintf(stderr, "ShapeOptions not implmented yet!\n");
    abort();
  case 56:
    fprintf(stderr, "PowOptions not implmented yet!\n");
    abort();
  case 57:
    fprintf(stderr, "ArgMinOptions not implmented yet!\n");
    abort();
  case 58:
    fprintf(stderr, "FakeQuantOptions not implmented yet!\n");
    abort();
  case 59:
    fprintf(stderr, "PackOptions not implmented yet!\n");
    abort();
  case 60:
    fprintf(stderr, "LogicalOrOptions not implmented yet!\n");
    abort();
  case 61:
    fprintf(stderr, "OneHotOptions not implmented yet!\n");
    abort();
  case 62:
    fprintf(stderr, "LogicalAndOptions not implmented yet!\n");
    abort();
  case 63:
    fprintf(stderr, "LogicalNotOptions not implmented yet!\n");
    abort();
  case 64:
    fprintf(stderr, "UnpackOptions not implmented yet!\n");
    abort();
  case 65:
    fprintf(stderr, "FloorDivOptions not implmented yet!\n");
    abort();
  case 66:
    fprintf(stderr, "SquareOptions not implmented yet!\n");
    abort();
  case 67:
    fprintf(stderr, "ZerosLikeOptions not implmented yet!\n");
    abort();
  case 68:
    fprintf(stderr, "FillOptions not implmented yet!\n");
    abort();
  case 69:
    fprintf(stderr, "BidirectionalSequenceLSTMOptions not implmented yet!\n");
    abort();
  case 70:
    fprintf(stderr, "BidirectionalSequenceRNNOptions not implmented yet!\n");
    abort();
  case 71:
    fprintf(stderr, "UnidirectionalSequenceLSTMOptions not implmented yet!\n");
    abort();
  case 72:
    fprintf(stderr, "FloorModOptions not implmented yet!\n");
    abort();
  case 73:
    fprintf(stderr, "RangeOptions not implmented yet!\n");
    abort();
  case 74:
    fprintf(stderr, "ResizeNearestNeighborOptions not implmented yet!\n");
    abort();
  case 75:
    fprintf(stderr, "LeakyReluOptions not implmented yet!\n");
    abort();
  case 76:
    fprintf(stderr, "SquaredDifferenceOptions not implmented yet!\n");
    abort();
  case 77:
    fprintf(stderr, "MirrorPadOptions not implmented yet!\n");
    abort();
  case 78:
    fprintf(stderr, "AbsOptions not implmented yet!\n");
    abort();
  case 79:
    fprintf(stderr, "SplitVOptions not implmented yet!\n");
    abort();
  case 80:
    fprintf(stderr, "UniqueOptions not implmented yet!\n");
    abort();
  case 81:
    fprintf(stderr, "ReverseV2Options not implmented yet!\n");
    abort();
  case 82:
    fprintf(stderr, "AddNOptions not implmented yet!\n");
    abort();
  case 83:
    fprintf(stderr, "GatherNdOptions not implmented yet!\n");
    abort();
  case 84:
    fprintf(stderr, "CosOptions not implmented yet!\n");
    abort();
  case 85:
    fprintf(stderr, "WhereOptions not implmented yet!\n");
    abort();
  case 86:
    fprintf(stderr, "RankOptions not implmented yet!\n");
    abort();
  case 87:
    fprintf(stderr, "ReverseSequenceOptions not implmented yet!\n");
    abort();
  case 88:
    fprintf(stderr, "MatrixDiagOptions not implmented yet!\n");
    abort();
  case 89:
    fprintf(stderr, "QuantizeOptions not implmented yet!\n");
    abort();
  case 90:
    fprintf(stderr, "MatrixSetDiagOptions not implmented yet!\n");
    abort();
  case 91:
    fprintf(stderr, "HardSwishOptions not implmented yet!\n");
    abort();
  case 92:
    fprintf(stderr, "IfOptions not implmented yet!\n");
    abort();
  case 93:
    fprintf(stderr, "WhileOptions not implmented yet!\n");
    abort();
  case 94:
    fprintf(stderr, "DepthToSpaceOptions not implmented yet!\n");
    abort();
  case 95:
    fprintf(stderr, "NonMaxSuppressionV4Options not implmented yet!\n");
    abort();
  case 96:
    fprintf(stderr, "NonMaxSuppressionV5Options not implmented yet!\n");
    abort();
  case 97:
    fprintf(stderr, "ScatterNdOptions not implmented yet!\n");
    abort();
  case 98:
    fprintf(stderr, "SelectV2Options not implmented yet!\n");
    abort();
  case 99:
    fprintf(stderr, "DensifyOptions not implmented yet!\n");
    abort();
  case 100:
    fprintf(stderr, "SegmentSumOptions not implmented yet!\n");
    abort();
  case 101:
    fprintf(stderr, "BatchMatMulOptions not implmented yet!\n");
    abort();
  case 102:
    fprintf(stderr, "CumsumOptions not implmented yet!\n");
    abort();
  case 103:
    fprintf(stderr, "CallOnceOptions not implmented yet!\n");
    abort();
  case 104:
    fprintf(stderr, "BroadcastToOptions not implmented yet!\n");
    abort();
  case 105:
    fprintf(stderr, "Rfft2dOptions not implmented yet!\n");
    abort();
  case 106:
    fprintf(stderr, "Conv3DOptions not implmented yet!\n");
    abort();
  case 107:
    fprintf(stderr, "HashtableOptions not implmented yet!\n");
    abort();
  case 108:
    fprintf(stderr, "HashtableFindOptions not implmented yet!\n");
    abort();
  case 109:
    fprintf(stderr, "HashtableImportOptions not implmented yet!\n");
    abort();
  case 110:
    fprintf(stderr, "HashtableSizeOptions not implmented yet!\n");
    abort();
  case 111:
    fprintf(stderr, "VarHandleOptions not implmented yet!\n");
    abort();
  case 112:
    fprintf(stderr, "ReadVariableOptions not implmented yet!\n");
    abort();
  case 113:
    fprintf(stderr, "AssignVariableOptions not implmented yet!\n");
    abort();
  case 114:
    fprintf(stderr, "RandomOptions not implmented yet!\n");
    abort();
  case 115:
    fprintf(stderr, "BucketizeOptions not implmented yet!\n");
    abort();
  case 116:
    fprintf(stderr, "GeluOptions not implmented yet!\n");
    abort();
  case 117:
    fprintf(stderr, "DynamicUpdateSliceOptions not implmented yet!\n");
    abort();
  case 118:
    fprintf(stderr, "UnsortedSegmentProdOptions not implmented yet!\n");
    abort();
  case 119:
    fprintf(stderr, "UnsortedSegmentMaxOptions not implmented yet!\n");
    abort();
  case 120:
    fprintf(stderr, "UnsortedSegmentMinOptions not implmented yet!\n");
    abort();
  case 121:
    fprintf(stderr, "UnsortedSegmentSumOptions not implmented yet!\n");
    abort();
  case 122:
    fprintf(stderr, "ATan2Options not implmented yet!\n");
    abort();
  case 123:
    fprintf(stderr, "SignOptions not implmented yet!\n");
    abort();
  case 124:
    fprintf(stderr, "BitcastOptions not implmented yet!\n");
    abort();
  case 125:
    fprintf(stderr, "BitwiseXorOptions not implmented yet!\n");
    abort();
  case 126:
    fprintf(stderr, "RightShiftOptions not implmented yet!\n");
    abort();
  default:
    fprintf(stderr, "unknown builtin option type!\n");
    abort();
  }
  scan_tabel(model, touched, base, explainer);
}

static void explain_fully_connected_options(const uint8_t model[],
                                            bool touched[],
                                            const size_t values[],
                                            size_t value_count) {
  const struct field fields[] = {
      {
          .type = I8,
          .fallback = "0",
          .identifier = "fused_activation_function",
          .explainer = explain_nop,
      },
      {
          .type = I8,
          .fallback = "0",
          .identifier = "weights_format",
          .explainer = explain_nop,
      },
      {
          .type = BOOL,
          .fallback = "false",
          .identifier = "keep_num_dims",
          .explainer = explain_nop,
      },
      {
          .type = BOOL,
          .fallback = "false",
          .identifier = "asymmetric_quantize_inputs",
          .explainer = explain_nop,
      },
      {
          .type = I8,
          .fallback = "0",
          .identifier = "quantized_bias_type",
          .explainer = explain_nop,
      },
      {
          .type = ARRAY_U8,
          .fallback = "<empty>",
          .identifier = "quant_spec",
          .explainer = explain_nop,
      },
  };
  const size_t field_count = sizeof(fields) / sizeof(fields[0]);
  explain_general(model, touched, values, value_count,
                  "schema.subgraphs.operators.builtin_options", fields,
                  field_count);
}
