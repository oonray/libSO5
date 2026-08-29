package so5

import (
	"fmt"
	"net"
  "so5/srv/logger"
)


type NetServer struct {
  Host string
  Port int
  con net.Listener
}

type NetData struct {
  Data []byte
  Len int
}

func (NetServer) New() *NetServer {
 return new(NetServer)
}

func (srv *NetServer) Listen() error {
  var err error = nil

  logger.Info.Printf("Attempting to listen on on %s:%d",srv.Host,srv.Port)
  srv.con, err = net.Listen("tcp", fmt.Sprintf("%s:%d",srv.Host,srv.Port))

  if(err!=nil){
    logger.Err.Printf("Could not listen on %s:%d, %s",srv.Host,srv.Port, err)
    return err
  }

  for {
    client, err := srv.con.Accept()
    if(err!=nil){
      logger.Err.Printf("error: %s",err)
      continue
    }

   //var done chan(struct{}) = make(chan(struct{}),10)

    go func(con net.Conn){
      var (
         n int = 0;
         err error;
         buff = make([]byte,1024)
      )

      defer func(){
        client.Close()
      }()

      n, err = client.Read(buff)

      if(err != nil){
          logger.Err.Printf("error: %s",err)
          return
      }

      if(len(buff)!=0){
          logger.Err.Printf("Buff %d: %s",len(buff),buff)
      }

      if(n > 0){
        client.Write([]byte("Recieved"))
        logger.Err.Printf("Read %d",n)
      }
    }(client)
  }

 return err
}
