cmake_minimum_required(VERSION 3.21)
project(strings_self_study LANGUAGES CXX)

function(add_exercise target source)
    add_executable(${target} ${source})
    set_target_properties(${target} PROPERTIES
        CXX_STANDARD 20
        CXX_STANDARD_REQUIRED YES
        CXX_EXTENSIONS NO
    )
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive- /utf-8)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

add_exercise(participant_card 01_participant_card.cpp)
add_exercise(lexicographic_append 02_lexicographic_append.cpp)
add_exercise(gift_price 03_gift_price.cpp)
add_exercise(archive_fields 04_archive_fields.cpp)
add_exercise(filename_filter 05_filename_filter.cpp)
add_exercise(tag_editor 06_tag_editor.cpp)
add_exercise(replace_all 07_replace_all.cpp)
add_exercise(show_command 08_show_command.cpp)
add_exercise(unwrap_view 09_unwrap_view.cpp)
add_exercise(label_lifetime 10_label_lifetime.cpp)
