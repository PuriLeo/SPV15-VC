OUTPUT_ARCH( "riscv" )

ENTRY(_mbr)

/* ================ SoC Parameters (DO NOT Modify) =========== */

memcpy = 0x41000058;	
memset = 0x41000150;

__fw_config_word = 0x00000001;
__aux_info		 = 0x00000000;

MEMORY
{
  flash (rxai!w)	: ORIGIN = 0x48000000,	LENGTH = __sys_flash_size
  iram	(wxa!ri)	: ORIGIN = 0x40000000 + 4 * (19 + 14),	LENGTH = __sram_size - 4 * (19 + 14)
  dram	(wxa!ri)	: ORIGIN = 0x60000000 + 4 * (19 + 14),	LENGTH = __sram_size - 4 * (19 + 14)
}

SECTIONS
{  
  .cold		:
  {
    KEEP (*(.header))
    KEEP (*(SORT(.preinit.*)))
    KEEP (*(SORT_NONE(.init)))
    KEEP (*(.dx*))
    KEEP (*(.version*))
    KEEP (*(.param*))
    FILL(0xFF);
    . = ALIGN(32);
  } >flash AT>flash
            
  .text			:
  {
    ASSERT (((ADDR(.text) % 32) == 0), "[Error] Section .text must be aligned to 32-byte boundary.");
    *(.text.unlikely .text.unlikely.*)
    *(.text.startup .text.startup.*)
    *(.fastcode .fastcode.*)
    *(.text .text.*)
    *(.gnu.linkonce.t.*)
    FILL(0xFF);
    . = ALIGN(32);
    __encrypted_bin_end = .;
  } >flash AT>flash 

  __encrypted_bin_addr = LOADADDR (.text);
  __encrypted_bin_size = __encrypted_bin_end - __encrypted_bin_addr;
  
  .rodata		:
  {
    *(.rdata)
    *(.rodata .rodata.*)
    *(.gnu.linkonce.r.*)
    . = ALIGN(8);
    *(.srodata.cst16)
    *(.srodata.cst8)
    *(.srodata.cst4)
    *(.srodata.cst2)
    *(.srodata .srodata.*) 
  } >flash AT>flash

  .mp3_code		:
  {
	*(SORT(.mp3_code.*))
  } >flash AT>flash
  
  .s1a_code		:
  {
	*(SORT(.s1a_code.*))
  } >flash AT>flash
    
  .midi_code	:
  {
	*(SORT(.midi_code.*))
  } >flash AT>flash
  
  .vorbis_code		:
  {
	*(SORT(.vorbis_code.*))
  } >flash AT>flash

  .iram_lalign 	:
  {
    . = ALIGN(4);
  } >flash AT>flash

  .iram_valign 	:
  {
    . = ALIGN(4);
  } >iram AT>flash

  .iram			:
  {
    __iram_lma = LOADADDR(.iram);
    __iram_start = ADDR(.iram);
    *(.iram)
    . = ALIGN(4);
    PROVIDE(__iram_end = .);
  } >iram AT>flash
  
  .data_lalign 	:
  {
    . = ALIGN(4);
  } >flash AT>flash

  .data_valign	:
  {
    . = ABSOLUTE(__iram_end) - ORIGIN(iram);
    . = ALIGN(4);
  } >dram AT>flash
  
  .data     	:
  {
    __data_lma = LOADADDR(.data);
    __data_start = ADDR(.data);
    *(.data .data.*)
    *(.gnu.linkonce.d.*)
    . = ALIGN(4);
    PROVIDE( __global_pointer$ = . + 0x800 );
	PROVIDE( __px_thread_pointer$ = . + 0x1800);    
    *(.sdata .sdata.* .sdata*)
    *(.gnu.linkonce.s.*)
	. = ALIGN(4);
	PROVIDE( __data_end = . );
    ASSERT (((LOADADDR(.data) % 4) == 0), "[Error] LMA of .data must be aligned to 4Byte.");
	ASSERT (((ADDR(.data) % 4) == 0), "[Error] VMA of .data must be aligned to 4Byte.");
  } >dram AT>flash

  .bss    		:
  {
	__bss_start = ADDR(.bss);
    *(.sbss*)
    *(.gnu.linkonce.sb.*)
    *(.bss .bss.*)
    *(.gnu.linkonce.b.*)
    *(COMMON)
  	. = ALIGN(4);
  	PROVIDE( __bss_end = . );
	ASSERT (((ADDR(.bss) % 4) == 0), "[Error] VMA of .bss must be aligned to 4Byte.");
	ASSERT (((SIZEOF(.bss) % 4) == 0), "[Error] The size of .bss must be multiples of 4.");
  } >dram AT>dram
    
  .overlayi_lalign      :
  {
    . = ALIGN(4);
  } >flash AT>flash

  .overlayi_valign      :
  {
    . = ABSOLUTE(__bss_end) - ABSOLUTE(__iram_end) - 0x20000000;
    . = ALIGN(4);
  } >iram AT>flash
  
  OVERLAY  			   :
  {
    .overlay_heap
    {
        __ram_heap_start = .+0x20000000;
    }
        
    .overlay_mp3 
    { 
    	*(.overlay_mp3*) 
    	__overlay_mp3_lma = LOADADDR(.overlay_mp3);
    	__overlay_mp3_start = ADDR(.overlay_mp3);
     	. = ALIGN(4);
	  	__overlay_mp3_end = .;
	  	__overlay_mp3_size = __overlay_mp3_end - __overlay_mp3_start;
    }
     
    .overlay_s1a 
    { 
    	*(.overlay_s1a*) 
    	__overlay_s1a_lma = LOADADDR(.overlay_s1a);
    	__overlay_s1a_start = ADDR(.overlay_s1a);
     	. = ALIGN(4);
	  	__overlay_s1a_end = .;
		__overlay_s1a_size = __overlay_s1a_end - __overlay_s1a_start;
    }
        
    .overlay_midi 
    { 
    	*(.overlay_midi*)
    	__overlay_midi_lma = LOADADDR(.overlay_midi);
    	__overlay_midi_start = ADDR(.overlay_midi);
     	. = ALIGN(4);
	  	__overlay_midi_end = .;
		__overlay_midi_size = __overlay_midi_end - __overlay_midi_start;
    }
    
    .overlay_ima
    { 
    	*(.overlay_ima*) 
    	__overlay_ima_lma = LOADADDR(.overlay_ima);
    	__overlay_ima_start = ADDR(.overlay_ima);
     	. = ALIGN(4);
     	__overlay_ima_end = .;
		__overlay_ima_size = __overlay_ima_end - __overlay_ima_start;
    }
    
    .overlay_vorbis
    { 
    	*(.overlay_vorbis*) 
    	__overlay_vorbis_lma = LOADADDR(.overlay_vorbis);
    	__overlay_vorbis_start = ADDR(.overlay_vorbis);
     	. = ALIGN(4);
     	__overlay_vorbis_end = .;
		__overlay_vorbis_size = __overlay_vorbis_end - __overlay_vorbis_start;
    }
    
    .overlay_flash_api
    {
    	*(.overlay_flash_api*) 
    	__overlay_flash_api_lma = LOADADDR(.overlay_flash_api);
    	__overlay_flash_api_start = ADDR(.overlay_flash_api);
     	. = ALIGN(4);
     	__overlay_flash_api_end = .;
		__overlay_flash_api_size = __overlay_flash_api_end - __overlay_flash_api_start;
		__heap_flash_api_start = ABSOLUTE(.) + 0x20000000;
    }
    
  } >iram AT>flash
  
  .img_lalign      :
  {
    . = ALIGN(4);
  } >flash AT>flash
  
  .media	:
  {
  	KEEP (*(.media))
	ASSERT (((LOADADDR(.media) % 4) == 0), "[Error] Section .media must be aligned to 4-byte boundary.");
	FILL(0xFF);
    . = ALIGN(4);
  } >flash AT>flash
  
  __media_file_addr 	= LOADADDR(.media);
  __media_file_size 	= SIZEOF(.media);
    
  .mod	:
  {
  	KEEP (*(.mod))
	ASSERT (((LOADADDR(.mod) % 4) == 0), "[Error] Section .mod must be aligned to 4-byte boundary.");
    FILL(0xFF);
    . = ALIGN(4);
  } >flash AT>flash
  
  __mod_file_addr 		= LOADADDR(.mod);
  __mod_file_size 		= SIZEOF(.mod);
    
  .bin_lalign    	:
  {
    . = ALIGN(4);
    __cpu_file_end = ABSOLUTE(.);
  	__next_4k_aligned_free_block_addr = ALIGN(4k);
  } >flash AT>flash
  
  __cpu_file_addr =  LOADADDR (.text);
  __cpu_file_size = __cpu_file_end - __cpu_file_addr;

  .stack 		ORIGIN(dram)+LENGTH(dram):   
  {
    PROVIDE( _sp = . );
  } >dram AT>dram
  
  __ram_heap_max_size = ADDR(.stack) - ADDR(.overlay_heap);
  __free_block_max_size = ORIGIN(flash) + LENGTH(flash) - __next_4k_aligned_free_block_addr;
}
