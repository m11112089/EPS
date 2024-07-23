################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
%.obj: ../%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: MSP430 Compiler'
	"C:/ti/ccs1000/ccs/tools/compiler/ti-cgt-msp430_20.2.0.LTS/bin/cl430" -vmspx --data_model=restricted --use_hw_mpy=F5 --include_path="C:/ti/ccs1000/ccs/ccs_base/msp430/include" --include_path="C:/Users/bensh/EPS100_BMU_freeRTOS_sampleCode1/EPS100_BMU_freeRTOS_sampleCode" --include_path="C:/Users/bensh/EPS100_BMU_freeRTOS_sampleCode1/EPS100_BMU_freeRTOS_sampleCode/freeRTOS" --include_path="C:/Users/bensh/EPS100_BMU_freeRTOS_sampleCode1/EPS100_BMU_freeRTOS_sampleCode/include" --include_path="C:/Users/bensh/EPS100_BMU_freeRTOS_sampleCode1/EPS100_BMU_freeRTOS_sampleCode/Minimal" --include_path="C:/Users/bensh/EPS100_BMU_freeRTOS_sampleCode1/EPS100_BMU_freeRTOS_sampleCode/tiDriver" --include_path="C:/Users/bensh/EPS100_BMU_freeRTOS_sampleCode1/EPS100_BMU_freeRTOS_sampleCode/liscoDriver" --include_path="C:/Users/bensh/EPS100_BMU_freeRTOS_sampleCode1/EPS100_BMU_freeRTOS_sampleCode/liscoDriver/bq25798" --include_path="C:/Users/bensh/EPS100_BMU_freeRTOS_sampleCode1/EPS100_BMU_freeRTOS_sampleCode/liscoDriver/bq40z50" --include_path="C:/Users/bensh/EPS100_BMU_freeRTOS_sampleCode1/EPS100_BMU_freeRTOS_sampleCode/source" --include_path="C:/ti/ccs1000/ccs/tools/compiler/ti-cgt-msp430_20.2.0.LTS/include" --advice:power=all --advice:hw_config=all --define=__MSP430FR5994__ --define=_MPU_ENABLE -g --printf_support=minimal --diag_warning=225 --diag_wrap=off --display_error_number --silicon_errata=CPU21 --silicon_errata=CPU22 --silicon_errata=CPU40 --preproc_with_compile --preproc_dependency="$(basename $(<F)).d_raw" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: "$<"'
	@echo ' '

%.obj: ../%.asm $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: MSP430 Compiler'
	"C:/ti/ccs1000/ccs/tools/compiler/ti-cgt-msp430_20.2.0.LTS/bin/cl430" -vmspx --data_model=restricted --use_hw_mpy=F5 --include_path="C:/ti/ccs1000/ccs/ccs_base/msp430/include" --include_path="C:/Users/bensh/EPS100_BMU_freeRTOS_sampleCode1/EPS100_BMU_freeRTOS_sampleCode" --include_path="C:/Users/bensh/EPS100_BMU_freeRTOS_sampleCode1/EPS100_BMU_freeRTOS_sampleCode/freeRTOS" --include_path="C:/Users/bensh/EPS100_BMU_freeRTOS_sampleCode1/EPS100_BMU_freeRTOS_sampleCode/include" --include_path="C:/Users/bensh/EPS100_BMU_freeRTOS_sampleCode1/EPS100_BMU_freeRTOS_sampleCode/Minimal" --include_path="C:/Users/bensh/EPS100_BMU_freeRTOS_sampleCode1/EPS100_BMU_freeRTOS_sampleCode/tiDriver" --include_path="C:/Users/bensh/EPS100_BMU_freeRTOS_sampleCode1/EPS100_BMU_freeRTOS_sampleCode/liscoDriver" --include_path="C:/Users/bensh/EPS100_BMU_freeRTOS_sampleCode1/EPS100_BMU_freeRTOS_sampleCode/liscoDriver/bq25798" --include_path="C:/Users/bensh/EPS100_BMU_freeRTOS_sampleCode1/EPS100_BMU_freeRTOS_sampleCode/liscoDriver/bq40z50" --include_path="C:/Users/bensh/EPS100_BMU_freeRTOS_sampleCode1/EPS100_BMU_freeRTOS_sampleCode/source" --include_path="C:/ti/ccs1000/ccs/tools/compiler/ti-cgt-msp430_20.2.0.LTS/include" --advice:power=all --advice:hw_config=all --define=__MSP430FR5994__ --define=_MPU_ENABLE -g --printf_support=minimal --diag_warning=225 --diag_wrap=off --display_error_number --silicon_errata=CPU21 --silicon_errata=CPU22 --silicon_errata=CPU40 --preproc_with_compile --preproc_dependency="$(basename $(<F)).d_raw" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


