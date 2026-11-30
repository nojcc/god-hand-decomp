/* cygnus-2.96 matched TU. */
typedef struct M2vDecState {
    char pad000[0x14];
    int bit_rate_value;                         /* 0x14 */
    int marker_bit;                             /* 0x18 */
    int vbv_buffer_size_value;                  /* 0x1C */
    char pad020[0x4];
    int load_intra_quantiser_matrix;            /* 0x24 */
    int load_non_intra_quantiser_matrix;        /* 0x28 */
    char pad02C[0x8];
    int extension_start_code;                   /* 0x34 */
    int number_of_frame_centre_offsets;         /* 0x38 */
    char pad03C[0x4];
    int extension_start_code_identifier;        /* 0x40 */
    int profile_and_level_indication;           /* 0x44 */
    int progressive_sequence;                   /* 0x48 */
    int chroma_format;                          /* 0x4C */
    int horizontal_size_extension;              /* 0x50 */
    int vertical_size_extension;                /* 0x54 */
    int bit_rate_extension;                     /* 0x58 */
    int vbv_buffer_size_extension;              /* 0x5C */
    int low_delay;                              /* 0x60 */
    int frame_rate_extension_n;                 /* 0x64 */
    int frame_rate_extension_d;                 /* 0x68 */
    int video_format;                           /* 0x6C */
    int colour_description;                     /* 0x70 */
    int colour_primaries;                       /* 0x74 */
    int transfer_characteristics;               /* 0x78 */
    int matrix_coefficients;                    /* 0x7C */
    int display_horizontal_size;                /* 0x80 */
    int display_vertical_size;                  /* 0x84 */
    int scalable_mode;                          /* 0x88 */
    int layer_id;                               /* 0x8C */
    int lower_layer_prediction_horizontal_size; /* 0x90 */
    int lower_layer_prediction_vertical_size;   /* 0x94 */
    int horizontal_subsampling_factor_m;        /* 0x98 */
    int horizontal_subsampling_factor_n;        /* 0x9C */
    int vertical_subsampling_factor_m;          /* 0xA0 */
    int vertical_subsampling_factor_n;          /* 0xA4 */
    int picture_mux_enable;                     /* 0xA8 */
    int mux_to_progressive_sequence;            /* 0xAC */
    int picture_mux_order;                      /* 0xB0 */
    int picture_mux_factor;                     /* 0xB4 */
    char pad0B8[0x4C];
    int f_code[4];                              /* 0x104 */
    int intra_dc_precision;                     /* 0x114 */
    int picture_structure;                      /* 0x118 */
    int top_field_first;                        /* 0x11C */
    int frame_pred_frame_dct;                   /* 0x120 */
    int concealment_motion_vectors;             /* 0x124 */
    int q_scale_type;                           /* 0x128 */
    int intra_vlc_format;                       /* 0x12C */
    int alternate_scan;                         /* 0x130 */
    int repeat_first_field;                     /* 0x134 */
    int chroma_420_type;                        /* 0x138 */
    int progressive_frame;                      /* 0x13C */
    int composite_display_flag;                 /* 0x140 */
    int v_axis;                                 /* 0x144 */
    int field_sequence;                         /* 0x148 */
    int sub_carrier;                            /* 0x14C */
    int burst_amplitude;                        /* 0x150 */
    int sub_carrier_phase;                      /* 0x154 */
    int load_chroma_intra_quantiser_matrix;     /* 0x158 */
    int load_chroma_non_intra_quantiser_matrix; /* 0x15C */
    int frame_centre_horizontal_offset[3];      /* 0x160 */
    int frame_centre_vertical_offset[3];        /* 0x16C */
    int reference_select_code;                  /* 0x178 */
    int forward_temporal_reference;             /* 0x17C */
    int backward_temporal_reference;            /* 0x180 */
    int lower_layer_temporal_reference;         /* 0x184 */
    int lower_layer_horizontal_offset;          /* 0x188 */
    int lower_layer_vertical_offset;            /* 0x18C */
    int spatial_temporal_weight_code_table_index; /* 0x190 */
    int lower_layer_progressive_frame;          /* 0x194 */
    int lower_layer_deinterlaced_field_select;  /* 0x198 */
    int copyright_flag;                         /* 0x19C */
    int copyright_identifier;                   /* 0x1A0 */
    int original_or_copy;                       /* 0x1A4 */
    int copyright_reserved;                     /* 0x1A8 */
    int copyright_number_1;                     /* 0x1AC */
    int copyright_number_2;                     /* 0x1B0 */
    int copyright_number_3;                     /* 0x1B4 */
    char pad1B8[0x11C];
    int bit_rate;                               /* 0x2D4 */
    int vbv_buffer_size;                        /* 0x2D8 */
    char pad2DC[0x2C];
    int expected_code;                          /* 0x308 */
    int expected_ext_id;                        /* 0x30C */
    int has_seq_scalable;                       /* 0x310 */
    int has_pic_spatial_scalable;               /* 0x314 */
    int chroma_blocks;                          /* 0x318 */
    char pad31C[0xA8];
    int pic_coding_ok;                          /* 0x3C4 */
    char pad3C8[0x58];
    int last_header;                            /* 0x420 */
    char pad424[0x14];
    int esc_count;                              /* 0x438 */
    char pad43C[0x58];
    int err_count;                              /* 0x494 */
} M2vDecState;

extern int D_0045A560[];
extern void calcHvSize(int *s);
extern void func_0036E378(void *a0);
extern void calcNumberOfFrameCentreOffsets(void *o);
extern void calcPictureCodingExt(int *a0);

#define REFILL()                                    \
    nxt = *p++;                                     \
    nxt <<= 8;                                      \
    nxt |= (unsigned char)*p++;                     \
    nxt <<= 8;                                      \
    nxt |= (unsigned char)*p++;                     \
    nxt <<= 8;                                      \
    nxt |= (unsigned char)*p++

#define GETBITS(n, dst)                                             \
    if (bitpos >= 32 - (n)) {                                       \
        bitpos -= 32 - (n);                                         \
        if (bitpos != 0) {                                          \
            acc |= nxt >> ((n) - bitpos);                           \
            (dst) = acc >> (32 - (n));                              \
            acc = nxt << bitpos;                                    \
        } else {                                                    \
            (dst) = acc >> (32 - (n));                              \
            acc = nxt;                                              \
        }                                                           \
        REFILL();                                                   \
    } else {                                                        \
        (dst) = acc >> (32 - (n));                                  \
        acc <<= (n);                                                \
        bitpos += (n);                                              \
    }

#define SKIPBITS(n)                                                 \
    bitpos += (n);                                                  \
    if (bitpos >= 32) {                                             \
        bitpos -= 32;                                               \
        acc = nxt << bitpos;                                        \
        REFILL();                                                   \
    } else {                                                        \
        acc <<= (n);                                                \
    }

#define SKIPMATRIX()                                                \
    {                                                               \
        int k;                                                      \
        for (k = 0; k < 64; k++) {                                  \
            SKIPBITS(8);                                            \
        }                                                           \
    }

/* Parse an MPEG-2 extension (sequence, display, quantiser matrix, copyright,
 * scalable, picture display, picture coding, spatial and temporal scalable) into
 * the decoder state at ctx+0x160, counting extensions that arrive after the wrong
 * header and ending the header run. */
__attribute__((section(".text.parseEsc")))
char *parseEsc(char *ctx, char *start)
{
    M2vDecState *d;
    char *p;
    unsigned int acc;
    unsigned int nxt;
    int bitpos;
    int n;
    int nb;

    d = (M2vDecState *)(ctx + 0x160);
    p = (char *)((int)start & ~3);
    bitpos = ((int)start - (int)p) * 8;
    d->esc_count = d->esc_count + 1;

    acc = *p++;
    acc <<= 8;
    acc |= (unsigned char)*p++;
    acc <<= 8;
    acc |= (unsigned char)*p++;
    acc <<= 8;
    acc |= (unsigned char)*p++;
    REFILL();

    acc <<= bitpos;
    if (bitpos != 0) {
        d->extension_start_code = acc | (nxt >> (32 - bitpos));
        acc = nxt << bitpos;
    } else {
        d->extension_start_code = acc;
        acc = nxt;
    }
    REFILL();

    GETBITS(4, d->extension_start_code_identifier);

    if ((d->expected_code != 0 && d->expected_code != 0x10) ||
        (d->expected_ext_id != 0 && d->expected_ext_id != d->extension_start_code_identifier)) {
        d->err_count = d->err_count + 1;
    }
    /* The 4 || 7 pair stays grouped: ungrouped, 5 instructions differ. */
    if ((d->last_header != 1 &&
         (d->extension_start_code_identifier == 1 || d->extension_start_code_identifier == 2 ||
          d->extension_start_code_identifier == 5)) ||
        (d->last_header != 3 &&
         (d->extension_start_code_identifier == 3 ||
          (d->extension_start_code_identifier == 4 || d->extension_start_code_identifier == 7) ||
          d->extension_start_code_identifier == 8 || d->extension_start_code_identifier == 9 ||
          d->extension_start_code_identifier == 10))) {
        d->err_count = d->err_count + 1;
    }

    switch (d->extension_start_code_identifier) {
    case 1:
        GETBITS(8, d->profile_and_level_indication);
        GETBITS(1, d->progressive_sequence);
        GETBITS(2, d->chroma_format);
        GETBITS(2, d->horizontal_size_extension);
        GETBITS(2, d->vertical_size_extension);
        GETBITS(12, d->bit_rate_extension);
        GETBITS(1, d->marker_bit);
        GETBITS(8, d->vbv_buffer_size_extension);
        GETBITS(1, d->low_delay);
        GETBITS(2, d->frame_rate_extension_n);
        GETBITS(5, d->frame_rate_extension_d);
        if (d->chroma_format != 1) {
            d->chroma_format = 1;
            d->err_count = d->err_count + 1;
        }
        d->chroma_blocks = D_0045A560[d->chroma_format];
        calcHvSize((int *)d);
        d->bit_rate = (d->bit_rate_extension << 18) | d->bit_rate_value;
        d->vbv_buffer_size = (d->vbv_buffer_size_extension << 10) | d->vbv_buffer_size_value;
        break;
    case 2:
        GETBITS(3, d->video_format);
        GETBITS(1, d->colour_description);
        if (d->colour_description != 0) {
            GETBITS(8, d->colour_primaries);
            GETBITS(8, d->transfer_characteristics);
            GETBITS(8, d->matrix_coefficients);
        }
        GETBITS(14, d->display_horizontal_size);
        GETBITS(1, d->marker_bit);
        GETBITS(14, d->display_vertical_size);
        break;
    case 3:
        GETBITS(1, d->load_intra_quantiser_matrix);
        if (d->load_intra_quantiser_matrix != 0) {
            SKIPMATRIX();
        }
        GETBITS(1, d->load_non_intra_quantiser_matrix);
        if (d->load_non_intra_quantiser_matrix != 0) {
            SKIPMATRIX();
        }
        GETBITS(1, d->load_chroma_intra_quantiser_matrix);
        if (d->load_chroma_intra_quantiser_matrix != 0) {
            SKIPMATRIX();
        }
        GETBITS(1, d->load_chroma_non_intra_quantiser_matrix);
        if (d->load_chroma_non_intra_quantiser_matrix != 0) {
            SKIPMATRIX();
        }
        func_0036E378(d);
        break;
    case 4:
        GETBITS(1, d->copyright_flag);
        GETBITS(8, d->copyright_identifier);
        GETBITS(1, d->original_or_copy);
        GETBITS(7, d->copyright_reserved);
        GETBITS(1, d->marker_bit);
        GETBITS(20, d->copyright_number_1);
        GETBITS(1, d->marker_bit);
        GETBITS(22, d->copyright_number_2);
        GETBITS(1, d->marker_bit);
        GETBITS(22, d->copyright_number_3);
        break;
    case 5:
        d->has_seq_scalable = 1;
        GETBITS(2, d->scalable_mode);
        GETBITS(4, d->layer_id);
        if (d->scalable_mode == 1) {
            GETBITS(14, d->lower_layer_prediction_horizontal_size);
            GETBITS(1, d->marker_bit);
            GETBITS(14, d->lower_layer_prediction_vertical_size);
            GETBITS(5, d->horizontal_subsampling_factor_m);
            GETBITS(5, d->horizontal_subsampling_factor_n);
            GETBITS(5, d->vertical_subsampling_factor_m);
            GETBITS(5, d->vertical_subsampling_factor_n);
        } else if (d->scalable_mode == 3) {
            GETBITS(1, d->picture_mux_enable);
            if (d->picture_mux_enable != 0) {
                GETBITS(1, d->mux_to_progressive_sequence);
            }
            GETBITS(3, d->picture_mux_order);
            GETBITS(3, d->picture_mux_factor);
        }
        break;
    case 7:
        calcNumberOfFrameCentreOffsets(d);
        for (n = 0; n < d->number_of_frame_centre_offsets; n++) {
            GETBITS(16, d->frame_centre_horizontal_offset[n]);
            GETBITS(1, d->marker_bit);
            GETBITS(16, d->frame_centre_vertical_offset[n]);
            GETBITS(1, d->marker_bit);
        }
        break;
    case 8:
        GETBITS(4, d->f_code[0]);
        GETBITS(4, d->f_code[1]);
        GETBITS(4, d->f_code[2]);
        GETBITS(4, d->f_code[3]);
        GETBITS(2, d->intra_dc_precision);
        GETBITS(2, d->picture_structure);
        GETBITS(1, d->top_field_first);
        GETBITS(1, d->frame_pred_frame_dct);
        GETBITS(1, d->concealment_motion_vectors);
        GETBITS(1, d->q_scale_type);
        GETBITS(1, d->intra_vlc_format);
        GETBITS(1, d->alternate_scan);
        GETBITS(1, d->repeat_first_field);
        GETBITS(1, d->chroma_420_type);
        GETBITS(1, d->progressive_frame);
        GETBITS(1, d->composite_display_flag);
        if (d->composite_display_flag != 0) {
            GETBITS(1, d->v_axis);
            GETBITS(3, d->field_sequence);
            GETBITS(1, d->sub_carrier);
            GETBITS(7, d->burst_amplitude);
            GETBITS(8, d->sub_carrier_phase);
        }
        calcHvSize((int *)d);
        calcPictureCodingExt((int *)d);
        if (d->pic_coding_ok == 0) {
            *(int *)(ctx + 0x154) = 0;
        }
        break;
    case 9:
        d->has_pic_spatial_scalable = 1;
        GETBITS(10, d->lower_layer_temporal_reference);
        GETBITS(1, d->marker_bit);
        GETBITS(15, d->lower_layer_horizontal_offset);
        GETBITS(1, d->marker_bit);
        GETBITS(15, d->lower_layer_vertical_offset);
        GETBITS(2, d->spatial_temporal_weight_code_table_index);
        GETBITS(1, d->lower_layer_progressive_frame);
        GETBITS(1, d->lower_layer_deinterlaced_field_select);
        break;
    case 10:
        GETBITS(2, d->reference_select_code);
        GETBITS(10, d->forward_temporal_reference);
        GETBITS(1, d->marker_bit);
        GETBITS(10, d->backward_temporal_reference);
        break;
    default:
        d->err_count = d->err_count + 1;
        break;
    }

    nb = bitpos + (p - start) * 8;
    d->expected_code = 0;
    d->expected_ext_id = 0;
    return start + (nb - 57) / 8;
}
