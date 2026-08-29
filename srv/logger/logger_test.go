package logger

import (
  "testing"
  "strings"
)

func TestLogNew(t *testing.T){
  var (
    err error
  )

  _, err = New("","","")
  if err == nil { 
    t.Log("Logger error handling is wrong! Called with 0 args")
    t.FailNow() }

  if !strings.Contains(err.Error(),"path") {
    t.Log("Wrong error provided, expected path error")
    t.FailNow() }

  _, err = New(".","","")
  if err == nil { 
    t.Log("Logger error handling is wrong! Called with 1 args")
    t.FailNow() }

  if !strings.Contains(err.Error(),"file") {
    t.Log("Wrong error provided, expected file error")
    t.FailNow() }

  _, err = New(".","file.txt","")
  if err == nil { 
    t.Log("Logger error handling is wrong! Called with 2 args")
    t.FailNow() }

  if !strings.Contains(err.Error(),"prefix") {
    t.Log("Wrong error provided, expected prefix error")
    t.FailNow() }
}

func TestLogInfo(*testing.T){
 /* var (
    lg *Logger
    err error
  )*/
}
