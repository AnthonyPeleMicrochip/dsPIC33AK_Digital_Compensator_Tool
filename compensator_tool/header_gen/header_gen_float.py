from . import register_format, HeaderGenContext


def _float32_literal(value) -> str:
    # 9 significant digits (FLT_DECIMAL_DIG) are enough to reproduce any float32 value exactly;
    # more digits are discarded by the compiler. No 'f' suffix: an integral value prints as "1".
    return f"{float(value):.9g}"


@register_format("FLOAT")
def generate_float_coefficients(ctx: HeaderGenContext) -> str:
    tf_z = ctx.compensator.transfer_function_z
    name = ctx.comp_name_string
    h = ""
    h += "// DSP IIR Filter Coefficients for Compensator: " + ctx.comp_display_name + " in FLOAT format \n"
    index = 0
    for each_coeff in tf_z.A_Terms_DSP_float:
        h += "#define " + name + "_A" + str(index + 1) + "                        (float) " + _float32_literal(each_coeff) + "\n"
        index += 1
    index = 0
    for each_coeff in tf_z.B_Terms_DSP_float:
        h += "#define " + name + "_B" + str(index) + "                        (float) " + _float32_literal(each_coeff) + "\n"
        index += 1
    h += "\n"
    return h
